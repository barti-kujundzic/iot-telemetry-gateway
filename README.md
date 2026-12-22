# IoT Telemetry Gateway

A multithreaded IoT telemetry gateway built with **C11, POSIX Threads, TCP sockets, Python, FastAPI, and PostgreSQL**.

The project simulates multiple IoT sensors that generate telemetry data, collects and processes readings concurrently in a C-based gateway, transmits them over TCP, and stores them in a PostgreSQL database through a Python backend.


## Architecture

The system follows a producer-consumer architecture with a C-based telemetry gateway and a Python backend.

```mermaid
flowchart TD
    A["Sensor Simulator<br/>5 Simulated Sensors"]

    subgraph Gateway["C Telemetry Gateway"]
        B["Producer Threads"]
        C["Thread-Safe Circular Buffer<br/>Mutex + Condition Variables"]
        D["Consumer Thread"]
        E["TCP Client<br/>JSON Serialization"]

        B --> C
        C --> D
        D --> E
    end

    F["Python TCP Server"]
    G[("PostgreSQL Database")]
    H["FastAPI REST Backend"]
    I["API Clients"]

    A --> B
    E -->|"TCP / JSON"| F
    F --> G
    G --> H
    H --> I
```

### Data Flow

1. Simulated sensors generate temperature and humidity readings.
2. Producer threads collect readings concurrently.
3. A thread-safe circular buffer synchronizes producers and the consumer.
4. The consumer sends readings to the Python TCP server over TCP.
5. The TCP server stores received readings in PostgreSQL.
6. FastAPI exposes stored telemetry and aggregate statistics through REST endpoints.


### C Telemetry Gateway in Action

The following screenshot shows the gateway running with five simulated sensors, concurrent data collection, TCP communication, and graceful shutdown.

![C Telemetry Gateway running](docs/images/gateway-running.png)


### Dockerized Infrastructure

The application infrastructure runs in Docker containers using Docker Compose.

The environment consists of three services:

- **PostgreSQL** – persistent telemetry storage.
- **FastAPI** – REST API for accessing sensor readings and statistics.
- **TCP Server** – receives telemetry data from the C gateway.

![Docker Compose services](docs/images/docker-services.png)


### FastAPI REST API

The backend exposes REST endpoints for retrieving sensor readings and telemetry statistics.

Interactive API documentation is available through Swagger UI.

![FastAPI Swagger UI](docs/images/fastapi-swagger.png)
![FastAPI Swagger UI](docs/images/fastapi-swagger2.png)
![FastAPI Swagger UI](docs/images/fastapi-swagger3.png)
## Features

### C Telemetry Gateway

- Written in C11 using POSIX threads.
- Multiple producer threads simulate independent sensors.
- Consumer thread processes incoming sensor readings.
- Thread-safe circular buffer implemented with a mutex and condition variables.
- Blocking behavior when the buffer is full or empty.
- Graceful shutdown using buffer closing and thread synchronization.
- TCP client for transmitting telemetry data.
- JSON-formatted messages sent over TCP.
- Local-only operation when the TCP server is unavailable.

### Python Backend

- TCP server receives telemetry messages from the C gateway.
- FastAPI provides REST endpoints for accessing telemetry data.
- PostgreSQL stores sensor readings.
- Database operations implemented using Psycopg.
- Environment-based database configuration.

### Testing and Quality

- C unit tests using CTest.
- Python API tests using Pytest.
- Memory checking with Valgrind.
- Thread safety checks with ThreadSanitizer.
- Automated CI pipeline using GitHub Actions.

### Containerization

- PostgreSQL, FastAPI, and TCP server run using Docker Compose.
- Docker containers provide a reproducible development environment.

## Technology Stack

| Area | Technologies |
|---|---|
| Systems programming | C11, POSIX Threads |
| Networking | TCP/IP, BSD sockets |
| Data serialization | JSON |
| Backend | Python, FastAPI |
| Database | PostgreSQL, Psycopg |
| Build system | CMake |
| Testing | CTest, Pytest |
| Debugging | GDB, Valgrind |
| Concurrency analysis | ThreadSanitizer |
| Containerization | Docker, Docker Compose |
| CI/CD | GitHub Actions |
| Version control | Git, GitHub |

## Project Structure

```text
iot-telemetry-gateway/
├── .github/
│   └── workflows/
│       └── ci.yml
├── backend/
│   ├── __init__.py
│   ├── db.py
│   ├── main.py
│   ├── schemas.py
│   └── tcp_server.py
├── gateway/
│   ├── include/
│   │   ├── buffer.h
│   │   ├── collector.h
│   │   ├── network.h
│   │   └── sensor.h
│   └── src/
│       ├── buffer.c
│       ├── collector.c
│       ├── main.c
│       ├── network.c
│       └── sensor.c
├── tests/
│   ├── test_api.py
│   ├── test_buffer.c
│   └── test_network.c
├── CMakeLists.txt
├── Dockerfile
├── docker-compose.yml
├── pytest.ini
└── requirements.txt
```

## Getting Started

### Prerequisites

- Linux or WSL2 with Ubuntu
- GCC or another C11-compatible compiler
- CMake
- Docker and Docker Compose
- Git

### 1. Clone the repository

```bash
git clone https://github.com/barti-kujundzic/iot-telemetry-gateway.git

cd iot-telemetry-gateway
```

### 2. Configure environment variables

Create a local `.env` file in the project root:

```env
DB_HOST=localhost
DB_PORT=5432
DB_NAME=iot_telemetry
DB_USER=iot_user
DB_PASSWORD=iot_dev_password
```

Use appropriate credentials for your environment. Do not commit `.env` files or real credentials.

### 3. Start the backend and database

```bash
docker compose up -d --build
```

This starts:

| Service | Address |
|---|---|
| FastAPI backend | http://localhost:8000 |
| Swagger API documentation | http://localhost:8000/docs |
| TCP server | localhost:9000 |
| PostgreSQL | localhost:5432 |

### 4. Build the C gateway

```bash
cmake -S . -B build

cmake --build build
```

### 5. Run the gateway

```bash
./build/iot_gateway
```

The gateway starts sensor producer threads, collects readings through the circular buffer, and transmits telemetry data to the TCP server.

### 6. Access the API

Interactive API documentation:

http://localhost:8000/docs

Available endpoints:

| Method | Endpoint | Description |
|---|---|---|
| GET | `/` | API information |
| GET | `/readings` | Retrieve sensor readings |
| GET | `/readings/{reading_id}` | Retrieve a specific reading |
| GET | `/sensors/{sensor_id}/readings` | Retrieve readings for a sensor |
| GET | `/stats` | Retrieve telemetry statistics |

Example:

```bash
curl http://localhost:8000/stats
```

Example response:

```json
{
  "total_readings": 52,
  "total_sensors": 5,
  "avg_temperature": 28.01,
  "avg_humidity": 53.55,
  "min_temperature": 20.5,
  "max_temperature": 34.6
}
```

The values above are illustrative and depend on the readings stored in the database.

## Testing

### Run C tests

```bash
ctest --test-dir build --output-on-failure
```

### Run Python tests

Create and activate a virtual environment if you want to run the Python tests locally:

```bash
python3 -m venv .venv

source .venv/bin/activate

pip install -r requirements.txt

pytest -v
```

The Python API tests require a running PostgreSQL instance with the expected database schema and environment variables configured.

### Memory and concurrency checks

Valgrind:

```bash
valgrind --leak-check=full ./build/iot_gateway
```

ThreadSanitizer build:

```bash
cmake -S . -B build-tsan \
  -DCMAKE_C_FLAGS="-fsanitize=thread -g -O1 -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=thread"

cmake --build build-tsan
```

### Continuous Integration

GitHub Actions automatically runs:

- C project configuration and compilation.
- CTest unit tests.
- Python tests with a PostgreSQL service.

The workflow is triggered by pushes and pull requests targeting `main` or `master`.

## Engineering Concepts Demonstrated

This project explores practical systems and backend engineering concepts:

- Multithreaded programming and producer-consumer architecture.
- Mutexes and condition variables.
- Thread-safe data structures.
- TCP socket communication.
- Client-server architecture.
- JSON-based data exchange.
- Relational database integration.
- REST API development.
- Containerized services.
- Automated testing and CI.

## Future Improvements

Potential extensions:

- MQTT communication using an MQTT broker.
- Automatic TCP reconnection and retry mechanisms.
- Sensor configuration through external configuration files.
- Real-time telemetry dashboard.
- Improved logging and monitoring.
- Performance and throughput benchmarking.
- Integration with physical sensors and embedded devices.

## Author

**Barti Kujundzic**

Computer Engineering Student

GitHub: [@barti-kujundzic](https://github.com/barti-kujundzic)