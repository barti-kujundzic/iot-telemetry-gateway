
from fastapi import FastAPI, HTTPException
from .db import DATABASE_CONFIG
import psycopg
from .schemas import SensorReading, SensorStatistics
from fastapi import FastAPI, HTTPException, Path

app = FastAPI(
    title="IoT Telemetry Gateway API",
    description="REST API for IoT sensor telemetry data",
    version="1.0.0"
)


@app.get("/")
def root():
    return {
        "message": "IoT Telemetry Gateway API is running"
    }


@app.get("/readings", response_model=list[SensorReading])
def get_readings(limit: int = 100):
    if limit < 1 or limit > 1000:
        raise HTTPException(
            status_code=400,
            detail="Limit must be between 1 and 1000"
        )

    query = """
        SELECT id, sensor_id, temperature, humidity, received_at
        FROM sensor_readings
        ORDER BY received_at DESC
        LIMIT %s;
    """

    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(query, (limit,))
            rows = cursor.fetchall()

    return [
        {
            "id": row[0],
            "sensor_id": row[1],
            "temperature": row[2],
            "humidity": row[3],
            "received_at": row[4]
        }
        for row in rows
    ]


@app.get("/readings/{reading_id}", response_model=SensorReading)
def get_reading(reading_id: int = Path(gt=0)):
    query = """
        SELECT id, sensor_id, temperature, humidity, received_at
        FROM sensor_readings
        WHERE id = %s;
    """

    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(query, (reading_id,))
            row = cursor.fetchone()

    if row is None:
        raise HTTPException(
            status_code=404,
            detail="Reading not found"
        )

    return {
        "id": row[0],
        "sensor_id": row[1],
        "temperature": row[2],
        "humidity": row[3],
        "received_at": row[4]
    }


@app.get("/sensors/{sensor_id}/readings", response_model=list[SensorReading])
def get_sensor_readings(sensor_id: int = Path(gt=0), limit: int = 100):
    if limit < 1 or limit > 1000:
        raise HTTPException(
            status_code=400,
            detail="Limit must be between 1 and 1000"
        )

    query = """
        SELECT id, sensor_id, temperature, humidity, received_at
        FROM sensor_readings
        WHERE sensor_id = %s
        ORDER BY received_at DESC
        LIMIT %s;
    """

    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(query, (sensor_id, limit))
            rows = cursor.fetchall()

    return [
        {
            "id": row[0],
            "sensor_id": row[1],
            "temperature": row[2],
            "humidity": row[3],
            "received_at": row[4]
        }
        for row in rows
    ]


@app.get("/stats", response_model=SensorStatistics)
def get_statistics():
    query = """
        SELECT
            COUNT(*) AS total_readings,
            COUNT(DISTINCT sensor_id) AS total_sensors,
            ROUND(AVG(temperature)::numeric, 2) AS avg_temperature,
            ROUND(AVG(humidity)::numeric, 2) AS avg_humidity,
            MIN(temperature) AS min_temperature,
            MAX(temperature) AS max_temperature
        FROM sensor_readings;
    """

    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(query)
            row = cursor.fetchone()

    return {
        "total_readings": row[0],
        "total_sensors": row[1],
        "avg_temperature": float(row[2]) if row[2] is not None else None,
        "avg_humidity": float(row[3]) if row[3] is not None else None,
        "min_temperature": row[4],
        "max_temperature": row[5]
    }
