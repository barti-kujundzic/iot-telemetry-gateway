
import psycopg
import pytest
from fastapi.testclient import TestClient

from backend.db import DATABASE_CONFIG
from backend.main import app


client = TestClient(app)


@pytest.fixture
def test_reading():
    """Create a temporary database reading for API tests."""

    sensor_id = 9999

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
            cursor.execute(query, (sensor_id, 23.5, 48.2))
            reading_id = cursor.fetchone()[0]

    yield {
        "id": reading_id,
        "sensor_id": sensor_id,
        "temperature": 23.5,
        "humidity": 48.2,
    }

    # Remove the temporary test record.
    with psycopg.connect(**DATABASE_CONFIG) as connection:
        with connection.cursor() as cursor:
            cursor.execute(
                "DELETE FROM sensor_readings WHERE id = %s;",
                (reading_id,)
            )


def test_root_endpoint():
    response = client.get("/")

    assert response.status_code == 200
    assert response.json()["message"] == (
        "IoT Telemetry Gateway API is running"
    )


def test_get_readings(test_reading):
    response = client.get("/readings?limit=1")

    assert response.status_code == 200
    assert len(response.json()) == 1


def test_get_single_reading(test_reading):
    reading_id = test_reading["id"]

    response = client.get(f"/readings/{reading_id}")

    assert response.status_code == 200
    assert response.json()["id"] == reading_id
    assert response.json()["sensor_id"] == 9999


def test_get_sensor_readings(test_reading):
    response = client.get("/sensors/9999/readings")

    assert response.status_code == 200

    readings = response.json()

    assert len(readings) >= 1
    assert all(item["sensor_id"] == 9999 for item in readings)


def test_get_statistics(test_reading):
    response = client.get("/stats")

    assert response.status_code == 200

    statistics = response.json()

    assert statistics["total_readings"] >= 1
    assert statistics["total_sensors"] >= 1
    assert statistics["avg_temperature"] is not None
    assert statistics["avg_humidity"] is not None


def test_readings_reject_invalid_limit():
    response = client.get("/readings?limit=0")

    assert response.status_code == 400


def test_reading_rejects_invalid_id():
    response = client.get("/readings/0")

    assert response.status_code == 422


def test_sensor_rejects_invalid_id():
    response = client.get("/sensors/0/readings")

    assert response.status_code == 422
