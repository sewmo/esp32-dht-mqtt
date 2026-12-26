# esp32-dht-mqtt

An ESP32 that sends temperature and humidity readings over encrypted MQTT.

**Created:** 28 June 2026  
**Last changed:** 28 June 2026

## About

Reads a DHT11 sensor every two seconds and publishes the values to an MQTT server. The connection is encrypted with TLS using a pre-shared key. It reconnects by itself when Wi-Fi or MQTT drops, and the server marks the device as `offline` if it disappears.

| Topic | Value |
|---|---|
| `sensors/esp32_01/temperature` | Temperature in °C |
| `sensors/esp32_01/humidity` | Humidity in % |
| `sensors/esp32_01/status` | `online` or `offline` |

The serial messages are in Romanian.

## Tools and libraries

- ESP32 development board and a DHT11 sensor on pin 27
- [PlatformIO](https://platformio.org) with the Arduino framework
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) by Adafruit
- [PubSubClient](https://github.com/knolleary/pubsubclient) for MQTT
- An MQTT server that supports TLS-PSK, such as Mosquitto

## Building

```
cp include/secrets.example.h include/secrets.h
# put your Wi-Fi and MQTT details in include/secrets.h
pio run -t upload
pio device monitor -b 115200
```

`include/secrets.h` is ignored by git, so your passwords stay on your computer.

## To do

- Show the readings on an LCD. The library is already listed in `platformio.ini` but isn't used yet.

## Known bugs

- If Wi-Fi is unavailable, the program waits forever and stops reading the sensor.

## License

MIT, see [LICENSE](LICENSE).
