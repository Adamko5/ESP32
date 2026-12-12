# Broadband source guide

The main loop in [arduino.cpp](arduino.cpp) reads serial input. [Jammer.cpp](Jammer.cpp) tracks the software session. [NrfTransceiver.cpp](NrfTransceiver.cpp) contains the hardware interface. The session does not use WifiScanner or SignalHistory.

## What the console can confirm

The same serial command requests a start while idle and a stop during a session. A session can also end when the controller detects its software deadline. The console reports software decisions and configured counts. It cannot verify RF activity or shutdown.

See the [project README](../README.md#auto-stop) for the deadline and its limitations.
