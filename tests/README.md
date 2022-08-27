# Test and bring-up sketches

| Folder | What it does | Used for |
|---|---|---|
| `response_time/` | Instrumented single-character build: timestamps the moment a character arrives over Wi-Fi and the moment all six servo commands are issued, and prints the difference | Software latency of the actuation path. The full pin response (**137 ms** average) was measured mechanically, with the ESP32 capacitive touch pin as a contact sensor at the top of the rack |
| `thermal_endurance/` | Drives all six pins up for 3 s and down for 1 s (75 % duty) for 30 minutes and logs temperature at fixed checkpoints | Thermal test: peak **33 °C** after 30 min from a 26 °C room |
| `bringup/` | Small PlatformIO programs for the SX1509 keyboard matrix, a single servo, and the Wi-Fi access point UI | Checking each subsystem on the final PCB before loading the full firmware (`cd bringup && pio run -e button_test`) |
