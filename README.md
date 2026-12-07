# eYSIP 2024 — Sentinel Drone

ROS-based drone-control work developed for eYSIP 2024 by Kedar Kenjalkar. The repository brings together ROS packages for a Sentinel/Pluto-style drone driver and controller, WhyCon pose tracking, PID-tuning messages/tools, and nRF24L01 Arduino transmitter/receiver sketches.

> **Project status:** This repository contains a mix of working infrastructure, task-specific launch files, and unfinished/reference controller code. In particular, `sentinel_drone/scripts/controller.py` still contains PID implementation placeholders and should not be treated as a flight-ready controller. Validate every component in simulation and on a safely restrained test setup before operating any aircraft.

## Contents

| Path | Purpose |
| --- | --- |
| `sentinel_drone/` | ROS control package, launch files, WhyCon/camera integration, and Python controller scripts. |
| `sentinel_drone_driver/` | ROS driver and message/service definitions for sending RC commands to a flight controller over MSP/serial. |
| `pid_msg/` | ROS package whose ROS package name is `pid_tune`; contains the `PidTune` message and tuning utilities. |
| `whycon/` | WhyCon ROS package for visual marker-based pose tracking. |
| `mav_comm/` | MAV message and planning/state-machine ROS packages. |
| `Receiver_final/Receiver_final.ino`, `Receiver.ino` | Arduino receiver sketches. |
| `Transmitter_final.ino`, `Joystick.ino` | Arduino joystick/transmitter sketches. |
| `position_hold.py` | Earlier standalone position-hold implementation/reference. |

## System requirements

The ROS code uses **ROS 1 and catkin** (`rospy`, `roslaunch`, and catkin package conventions), not ROS 2. Python scripts use Python 3. Ubuntu 20.04 with ROS Noetic is a reasonable starting point; the repository does not pin a supported ROS/Ubuntu version, so older ROS 1 environments may require dependency or Python adjustments.

You will need:

- A ROS 1 desktop installation and catkin tools (`catkin_make` is used below).
- The ROS packages required by the launch files and scripts: `geometry_msgs`, `std_msgs`, `sensor_msgs`, `image_transport`, `cv_bridge`, `image_view`, `usb_cam`, `plotjuggler_ros`, and the repository's WhyCon and message packages.
- Python dependencies used by selected scripts, including NumPy, SciPy, and `yamspy` (the hardware driver).
- For hardware operation: a compatible flight controller running firmware with MSP support, a correctly connected serial interface, and a camera/WhyCon marker arrangement if using visual positioning.
- For Arduino radio sketches: Arduino IDE or CLI, a compatible board, an nRF24L01+ module at each endpoint, and the RF24 Arduino library.

Some scripts also import `edrone_client` messages. That package is not present in the repository tree, so the legacy `position_hold.py` may require a separate package or code adaptation.

## ROS workspace setup

1. Install ROS 1 for your Ubuntu release and initialize rosdep if you have not already:

   ```bash
   sudo rosdep init
   rosdep update
   ```

2. Create a catkin workspace and clone this repository into its `src` directory:

   ```bash
   mkdir -p ~/catkin_ws/src
   cd ~/catkin_ws/src
   git clone https://github.com/kedargh/eYSIP-2024-Kedar-Kenjalkar.git
   ```

3. Install available package dependencies and build. For Noetic, for example:

   ```bash
   cd ~/catkin_ws
   rosdep install --from-paths src --ignore-src -r -y
   catkin_make
   ```

   If rosdep reports dependencies it cannot resolve, install the matching ROS packages for your distribution or consult the relevant package's documentation. In particular, external packages such as `edrone_client` may need to be supplied separately for legacy scripts.

4. Source ROS and the workspace in every terminal used for ROS commands:

   ```bash
   source /opt/ros/noetic/setup.bash
   source ~/catkin_ws/devel/setup.bash
   ```

   To source the workspace automatically in new Bash shells:

   ```bash
   echo 'source ~/catkin_ws/devel/setup.bash' >> ~/.bashrc
   ```

5. Confirm that the packages are discoverable:

   ```bash
   rospack find sentinel_drone
   rospack find sentinel_drone_driver
   rospack find pid_tune
   ```

## Running the ROS components

Start the ROS master in its own terminal:

```bash
roscore
```

### WhyCon, camera, and PID-tuning GUI launch

The `task_4a.launch` launch file includes the package's WhyCon and USB camera launch files, PlotJuggler, a PID-tuning node, and an image viewer. It expects camera hardware/configuration and compatible external ROS packages to be available:

```bash
roslaunch sentinel_drone task_4a.launch
```

This launch file does **not** by itself make the hardware driver or an operational flight controller. Review the selected launch file and connected topics before use. Other task launch files are under `sentinel_drone/launch/` (for example `task_1.launch`, `task_2.launch`, and `task_4a_submission.launch`); their dependencies and simulation assets may be specific to the original eYSIP environment.

### Position-hold controller

The package's `position_hold.py` subscribes to `/whycon/poses`, publishes `/drone_command` and error topics, and has a setpoint initially set to `[5, 10, 23]`. Its command message is imported from `edrone_client`, and its PID-tuning callbacks are currently `pass`; verify that the required message package, coordinate frame, setpoint, and controller implementation match your environment before attempting to run it. The standalone root-level `position_hold.py` is an earlier copy/reference.

The `controller.py` script uses `sentinel_drone_driver` messages and publishes commands on `/sentinel_drone/rc_command`, but it contains explicit TODO/placeholder sections in the PID calculations and tuning. It is not ready to control a real drone without completing and testing those sections.

### Inspect ROS topics and nodes

With the appropriate launch components running, useful ROS 1 diagnostics include:

```bash
rosnode list
rostopic list
rostopic echo /whycon/poses
rostopic info /sentinel_drone/rc_command
```

Topic names depend on which controller/launch file you run. Do not publish arbitrary RC commands to a powered aircraft.

## Hardware driver (experimental)

The `sentinel_drone_driver/scripts/driver.py` node interfaces with a flight controller using `yamspy` and MSP over a serial port. The script currently uses `/dev/ttyAMA0` at 115200 baud. Before using it:

1. Check that the selected port and baud rate match your flight controller; update `SERIAL_PORT` in `driver.py` if needed.
2. Install `yamspy` in the same Python environment used by ROS, and verify that the user has permission to access the serial device. Do not run competing programs against the same port.
3. Inspect the flight-controller firmware, AUX channel/arming configuration, RC channel ordering, failsafe behavior, and every min/max throttle/axis limit in the code.
4. Test with propellers removed and the aircraft secured. Verify that loss of ROS messages leads to a safe disarm and that the shutdown behavior works before any flight test.

The driver subscribes to `/sentinel_drone/rc_command` (`sentinel_drone_driver/RCMessage`) and exposes `/sentinel_drone/cmd/arming` and `/sentinel_drone/cmd/reboot` services (`sentinel_drone_driver/CommandBool`). The driver source defines a 1-second inactivity timeout and disarms on shutdown. These software safeguards are not a substitute for the flight controller's own failsafe or a physical emergency stop. Package only what is needed and inspect its runtime behavior; the provided scripts do not constitute a validated safety system.

## Arduino nRF24L01+ sketches

The root-level `Transmitter_final.ino` reads joystick axes from `A0` and `A1` and the switch input from `A2`, then sends the three integer values using the RF24 library. `Receiver_final/Receiver_final.ino` is the corresponding receiver sketch. The repository also contains earlier `Joystick.ino` and `Receiver.ino` sketches.

General setup:

1. Install the RF24 library in Arduino IDE's Library Manager (or through the Arduino CLI library manager).
2. Open and upload the transmitter sketch to the joystick-side board and the receiver sketch to the receiving board. Select the correct board and serial port.
3. Wire each nRF24L01+ module to its board's SPI pins and the CE/CSN pins specified in the sketch. Use the module's required supply voltage and adequate decoupling; do not assume a bare radio module tolerates 5 V power.
4. Ensure both sketches use matching radio addresses, data rate, and payload structure. Confirm reception using the serial monitor at the baud rate in the sketch before connecting the receiver to any flight-control input.

The Arduino sketches are a separate radio-control path; the repository does not document a complete integration between this radio link and the ROS/MSP driver. Do not combine them or connect outputs to flight hardware without checking protocols, wiring, and failsafes.

## Configuration and tuning

- Set the WhyCon target coordinates in the controller to match the marker's measured coordinates and coordinate frame. Do not assume the example `[5, 10, 23]` is valid for another scene.
- Tune PID gains gradually in simulation or a non-flight test environment. Confirm axis signs, units, sampling interval, output bounds, and integral anti-windup behavior before enabling motors.
- The controller may publish error values intended for plotting. Use `rostopic echo` to check the actual topic names and message types before configuring PlotJuggler.
- Save a known-safe configuration and provide a tested emergency stop/disarm path before hardware trials.

## Troubleshooting

- **`roslaunch` cannot find a package:** source `/opt/ros/<distro>/setup.bash` and `~/catkin_ws/devel/setup.bash`; rebuild the workspace and check `rospack find <package>`.
- **Catkin build fails:** run `rosdep install --from-paths src --ignore-src -r -y`, check for missing external packages, and verify the ROS distribution matches the package dependencies.
- **Python import errors:** install dependencies into the Python environment used by ROS. `edrone_client` is not included here; the legacy position-hold script depends on it.
- **No WhyCon poses:** verify camera topic availability, camera permissions, marker visibility/lighting, WhyCon launch configuration, and `rostopic echo /whycon/poses`.
- **Driver cannot open serial port:** check `SERIAL_PORT`, cable/serial wiring, permissions, baud rate, and whether another process is already using the port.
- **No nRF24 reception:** verify power/decoupling, SPI and CE/CSN wiring, matching radio settings and addresses, and serial output on both boards.

## License and attribution

The repository contains multiple bundled ROS packages with their own license metadata; some package manifests still say `TODO`. Check the license files and upstream attribution for each component before redistributing or reusing the code. The `whycon/` package includes its own license file.
