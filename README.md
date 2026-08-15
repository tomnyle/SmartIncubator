# SmartIncubator

ESP32 Smart Incubator with Home Assistant MQTT Discovery.

## Garden feature modules

This repository now includes a modular Garden control stack under `/include/garden` and `/src/garden`:

- `GardenProfile` plant presets for moisture thresholds
- `SensorManager` validated sensor ingestion
- `IrrigationManager` AUTO/MANUAL pump logic with hysteresis, lockout, and safety timeout
- `ClimateManager` fan/mist control hooks
- `GardenMqttService` MQTT topic + Home Assistant discovery publishing
- `GardenSystem` integration manager for commands, sensors, and periodic control ticks

### Garden MQTT topics

- Availability (retained + LWT): `smartfarm/garden/status`
- Mode: `smartfarm/garden/mode/set`, `smartfarm/garden/mode/state`
- Profile: `smartfarm/garden/profile/set`, `smartfarm/garden/profile/state`
- Actuators: `smartfarm/garden/{pump|fan|mist}/set`, `smartfarm/garden/{pump|fan|mist}/state`
- Sensors: `smartfarm/garden/{soil_moisture|air_temp|air_humidity}`

### AUTO irrigation defaults

- `minMoisture = 35%`
- `maxMoisture = 45%`
- lockout anti-chatter: `30s`
- safety timeout: `120s`

In `MANUAL` mode, auto irrigation is ignored and pump command topics are respected.
