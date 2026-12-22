
from db import save_reading

reading_id = save_reading(
    sensor_id=1,
    temperature=24.5,
    humidity=55.2
)

print(f"Reading saved successfully. ID: {reading_id}")
