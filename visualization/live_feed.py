from pathlib import Path
import time

import matplotlib.pyplot as plt
import numpy as np
import serial

arduino = serial.Serial("COM3", 115200, timeout=0.1)

run_duration = 30 * 60
start_time = time.monotonic()
output_dir = Path(__file__).resolve().parent

plt.ion()
fig_vis, ax1 = plt.subplots()
fig_conf, ax2 = plt.subplots()

vis = ax1.imshow(np.zeros((30, 30)), origin="lower", cmap="RdYlGn_r", vmin=0, vmax=2) 
conf = ax2.imshow(np.zeros((30, 30)), origin="lower", cmap="viridis", vmin=0, vmax=10)

ax1.set_title("Visibility")
ax2.set_title("Confidence")

rows = []

try:
    while (plt.fignum_exists(fig_vis.number)
           and plt.fignum_exists(fig_conf.number)
           and time.monotonic() - start_time < run_duration):
        try:
            data = arduino.readline().decode().strip()
            
            if data == "MAP_START":
                rows = []

            elif data == "MAP_END":
                if len(rows) == 30:
                    grid = np.array(rows)

                    occupied = grid // 100
                    observed = (grid // 10) % 10
                    count = grid % 10

                    vis.set_data(observed * (1 + occupied))
                    conf.set_data(observed * (count + 1))

                    plt.pause(0.001)

            elif data:
                rows.append([int(x) for x in data.split(",")])
        except UnicodeDecodeError:
            continue


except KeyboardInterrupt:
    pass

finally:
    arduino.close()

plt.ioff()
fig_vis.savefig(output_dir / "visibility.png")
fig_conf.savefig(output_dir / "confidence.png")
plt.show()