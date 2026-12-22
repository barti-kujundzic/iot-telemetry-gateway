
import socket
import json

from .db import save_reading

HOST = "0.0.0.0"
PORT = 9000


def process_message(line):
    try:
        message = json.loads(line)

        sensor_id = int(message["sensor_id"])
        temperature = float(message["temperature"])
        humidity = float(message["humidity"])

        reading_id = save_reading(
            sensor_id,
            temperature,
            humidity
        )

        print(
            f"[DATABASE] Saved reading #{reading_id} | "
            f"Sensor: {sensor_id} | "
            f"Temperature: {temperature:.1f} C | "
            f"Humidity: {humidity:.1f} %"
        )

    except (json.JSONDecodeError, KeyError, TypeError, ValueError) as error:
        print(f"[ERROR] Invalid message: {error}")

    except Exception as error:
        print(f"[DATABASE ERROR] {error}")


def start_server():
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind((HOST, PORT))
    server.listen(1)

    print(f"[SERVER] Listening on {HOST}:{PORT}")

    while True:
        connection, address = server.accept()

        print(f"[SERVER] Connection from {address}")

        with connection:
            buffer = ""

            while True:
                data = connection.recv(1024)

                if not data:
                    break

                buffer += data.decode("utf-8")

                while "\n" in buffer:
                    line, buffer = buffer.split("\n", 1)

                    if line.strip():
                        process_message(line)

        print("[SERVER] Client disconnected")


if __name__ == "__main__":
    start_server()
