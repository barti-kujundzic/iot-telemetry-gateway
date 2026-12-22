
import os

import psycopg
from dotenv import load_dotenv

load_dotenv()

DATABASE_CONFIG = {
    "host": os.getenv("DB_HOST", "localhost"),
    "port": int(os.getenv("DB_PORT", "5432")),
    "dbname": os.getenv("DB_NAME", "iot_telemetry"),
    "user": os.getenv("DB_USER", "iot_user"),
    "password": os.getenv("DB_PASSWORD"),
}


def save_reading(sensor_id, temperature, humidity):
    query = """
        INSERT INTO sensor_readings (
            sensor_id,
            temperature,
            humidity
        )
        VALUES (%s, %s, %s)
        RETURNING id;
    """

    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(
                query,
                (sensor_id, temperature, humidity)
            )
            reading_id = cursor.fetchone()[0]

    return reading_id
