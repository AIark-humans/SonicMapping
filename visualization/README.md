# Run the live viewer

1. Open the [main mapping sketch](../firmware/ultraSonic/ultraSonic.ino) in Arduino integrated development environment (IDE). Select **Arduino Uno**, install the **Servo** library if needed, and upload the sketch. See the [hardware guide](../hardware/README.md) for the wiring.
2. Install the viewer dependencies from the repository root.

   ```sh
   python -m pip install -r visualization/requirements.txt
   ```

3. Set the port in [live_feed.py](live_feed.py) to the port shown in Arduino IDE. The script ships with `COM3` selected. Close Arduino Serial Monitor to free the port.
4. Start the viewer from the repository root.

   ```sh
   python visualization/live_feed.py
   ```

The viewer reads the 115200-baud serial stream and opens visibility and confidence windows. It saves `visibility.png` and `confidence.png` beside the script when the session ends. A session runs for up to 30 minutes.

Use the main sketch with this viewer. The [short-range variant](../firmware/variants/ultraSonic_60cm/ultraSonic_60cm.ino) emits a diagnostic text line on a missed echo, while the viewer expects numeric rows and frame markers.
