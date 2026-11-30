"""
Spectrometer UART client.

Reads result blocks from the STM32 over a serial port and plots them:
    - Calibrated Data -> red dots
    - Measured Data   -> green dots (newest block replaces the previous one)

Expected block format (an optional "[tick] " prefix on any line is ignored):

    Calibrated Data            (or: Measured Data)
    ----------
    <lambda index> | <intensity value>
    ...
    ----------

Requires: pyserial, matplotlib
"""

import queue
import re
import threading

import matplotlib.pyplot as plt
import serial

# ---------------------------------------------------------------- settings --
PORT = "COM3"
BAUD = 115200
X_MIN, X_MAX = 0, 7          # bin numbering 0..7
Y_MIN, Y_MAX = 0, 4096       # 12-bit ADC range
GUI_POLL_MS = 100            # how often the window checks for new data
RECONNECT_S = 2.0            # wait between attempts to open the port

HEADERS = {
    "calibrated data": "calibrated",
    "measured data": "measured",
}

TICK_PREFIX = re.compile(r"^\s*\[\d+\]\s*")   # matches "[1234] " from LOG()


# ------------------------------------------------------------------ parser --
class BlockParser:
    """Line-by-line state machine that turns text into complete data blocks."""

    IDLE, WAIT_OPEN, IN_BLOCK = range(3)

    def __init__(self):
        self.state = self.IDLE
        self.kind = None
        self.points = []

    @staticmethod
    def _clean(line):
        line = TICK_PREFIX.sub("", line)
        return line.strip()

    @staticmethod
    def _header_kind(line):
        key = " ".join(line.lower().split())   # collapse repeated spaces
        return HEADERS.get(key)

    @staticmethod
    def _is_separator(line):
        return len(line) > 0 and set(line) == {"-"}

    @staticmethod
    def _parse_point(line):
        parts = line.split("|")
        if len(parts) != 2:
            return None
        try:
            return int(parts[0].strip()), int(parts[1].strip())
        except ValueError:
            return None

    def _start(self, kind):
        self.kind = kind
        self.points = []
        self.state = self.WAIT_OPEN

    def _reset(self):
        self.state = self.IDLE
        self.kind = None
        self.points = []

    def feed(self, raw_line):
        """Feed one line. Returns (kind, points) when a block completes, else None."""
        line = self._clean(raw_line)
        if not line:
            return None

        # A header always starts a fresh block, even mid-block.
        kind = self._header_kind(line)
        if kind is not None:
            self._start(kind)
            return None

        if self.state == self.WAIT_OPEN:
            if self._is_separator(line):
                self.state = self.IN_BLOCK
            else:
                self._reset()                 # header not followed by dashes
            return None

        if self.state == self.IN_BLOCK:
            if self._is_separator(line):      # closing separator
                result = (self.kind, sorted(self.points)) if self.points else None
                self._reset()
                return result
            point = self._parse_point(line)
            if point is None:
                self._reset()                 # malformed line: drop the block
            else:
                self.points.append(point)
            return None

        return None                           # IDLE: ignore everything else


# ------------------------------------------------------------ serial thread --
class SerialReader(threading.Thread):
    """Reads the port in the background and posts results to a queue."""

    def __init__(self, port, baud, out_queue):
        super().__init__(daemon=True)
        self.port = port
        self.baud = baud
        self.out = out_queue
        self.stop_event = threading.Event()
        self.parser = BlockParser()

    def stop(self):
        self.stop_event.set()

    def run(self):
        while not self.stop_event.is_set():
            try:
                with serial.Serial(self.port, self.baud, timeout=0.2) as ser:
                    self.out.put(("status", f"Connected to {self.port} @ {self.baud}"))
                    self._read_loop(ser)
            except serial.SerialException as exc:
                self.out.put(("status", f"{self.port} unavailable ({exc}); retrying..."))
                self.stop_event.wait(RECONNECT_S)

    def _read_loop(self, ser):
        buffer = b""
        while not self.stop_event.is_set():
            chunk = ser.read(ser.in_waiting or 1)   # blocks at most `timeout`
            if not chunk:
                continue
            buffer += chunk
            # Only hand complete lines to the parser; keep the remainder.
            while b"\n" in buffer:
                raw, buffer = buffer.split(b"\n", 1)
                line = raw.decode("ascii", errors="replace")
                block = self.parser.feed(line)
                if block is not None:
                    self.out.put(("block",) + block)


# --------------------------------------------------------------------- GUI --
def main():
    data_queue = queue.Queue()
    reader = SerialReader(PORT, BAUD, data_queue)

    fig, ax = plt.subplots(figsize=(8, 5))
    fig.canvas.manager.set_window_title("Spectrometer Client")

    cal_line, = ax.plot([], [], "o", color="red", label="Calibrated")
    mes_line, = ax.plot([], [], "o", color="green", label="Measured")

    ax.set_xlim(X_MIN - 0.5, X_MAX + 0.5)     # small margin so edge dots are visible
    ax.set_ylim(Y_MIN, Y_MAX)
    ax.set_xticks(range(X_MIN, X_MAX + 1))
    ax.set_xlabel("Lambda index")
    ax.set_ylabel("Intensity (ADC counts)")
    ax.grid(True, alpha=0.3)
    ax.legend(loc="upper right")
    ax.set_title(f"Waiting for {PORT}...")

    def poll_queue():
        changed = False
        while True:
            try:
                msg = data_queue.get_nowait()
            except queue.Empty:
                break
            if msg[0] == "status":
                ax.set_title(msg[1])
            elif msg[0] == "block":
                _, kind, points = msg
                xs = [p[0] for p in points]
                ys = [p[1] for p in points]
                target = cal_line if kind == "calibrated" else mes_line
                target.set_data(xs, ys)       # replaces the previous block
                ax.set_title(f"Last update: {kind} data ({len(points)} points)")
            changed = True
        if changed:
            fig.canvas.draw_idle()

    timer = fig.canvas.new_timer(interval=GUI_POLL_MS)
    timer.add_callback(poll_queue)

    def on_close(_event):
        timer.stop()
        reader.stop()

    fig.canvas.mpl_connect("close_event", on_close)

    reader.start()
    timer.start()
    plt.show()                                # blocks until the window closes
    reader.join(timeout=1.0)


if __name__ == "__main__":
    main()