from datetime import datetime

from pydantic import BaseModel, ConfigDict, Field


class SensorReading(BaseModel):
    id: int
    sensor_id: int = Field(gt=0)
    temperature: float = Field(ge=-50, le=150)
    humidity: float = Field(ge=0, le=100)
    received_at: datetime

    model_config = ConfigDict(from_attributes=True)


class SensorStatistics(BaseModel):
    total_readings: int
    total_sensors: int
    avg_temperature: float | None
    avg_humidity: float | None
    min_temperature: float | None
    max_temperature: float | None