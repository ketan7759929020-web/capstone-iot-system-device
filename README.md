# Task 04: Capstone — Complete IoT System

## System Architecture
- **Firmware (`firmware/main.ino`):** Reads sensor telemetry, controls an actuator based on temperature threshold, and posts JSON payloads periodically using non-blocking `millis()` timing.
- **Dashboard (`dashboard/index.html`):** Displays device status, temperature, humidity, and actuator state.

## Power and Reliability Considerations
- **Non-Blocking Loop:** Uses `millis()` and backoff intervals instead of blocking delays so periodic sampling and reconnection attempts remain predictable.
- **Network Resilience:** Checks `WiFi.status()` before sending data and retries connection attempts cleanly if Wi-Fi drops.
- **Power Efficiency:** Sends telemetry on a controlled periodic interval rather than continuous tight polling, and sets bounded HTTP timeouts.

## Secrets Management
No Wi-Fi passwords, API keys, or credentials are stored in the repository. Local secrets should be supplied via untracked local configuration/build flags at compile time.
