import sqlite3
from pathlib import Path

DB_PATH = Path(__file__).parent / "tramuntana.db"


def get_connection():
    return sqlite3.connect(DB_PATH)


def initialise_database():
    with get_connection() as connection:
        connection.execute(
            """
            CREATE TABLE IF NOT EXISTS observations (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                received_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
                station_id TEXT NOT NULL,
                temperature_c REAL,
                humidity_pct REAL,
                pressure_hpa REAL,
                dew_point_c REAL,
                absolute_humidity_gm3 REAL,
                wifi_rssi INTEGER
            )
            """
        )


def insert_observation(data):
    with get_connection() as connection:
        connection.execute(
            """
            INSERT INTO observations (
                station_id,
                temperature_c,
                humidity_pct,
                pressure_hpa,
                dew_point_c,
                absolute_humidity_gm3,
                wifi_rssi
            )
            VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            (
                data["station_id"],
                data["temperatureC"],
                data["humidityPct"],
                data["pressureHpa"],
                data["dewPointC"],
                data["absoluteHumidityGm3"],
                data["wifiRssi"],
            ),
        )

def get_latest_observation():
    with get_connection() as connection:
        connection.row_factory = sqlite3.Row

        row = connection.execute(
            """
            SELECT
                id,
                received_at,
                station_id,
                temperature_c,
                humidity_pct,
                pressure_hpa,
                dew_point_c,
                absolute_humidity_gm3,
                wifi_rssi
            FROM observations
            ORDER BY id DESC
            LIMIT 1
            """
        ).fetchone()

        if row is None:
            return None

        return dict(row)

def get_observation_history(hours=24):
    with get_connection() as connection:
        connection.row_factory = sqlite3.Row

        rows = connection.execute(
            """
            SELECT
                id,
                received_at,
                station_id,
                temperature_c,
                humidity_pct,
                pressure_hpa,
                dew_point_c,
                absolute_humidity_gm3,
                wifi_rssi
            FROM observations
            WHERE received_at >= datetime('now', ?)
            ORDER BY received_at ASC
            """,
            (f"-{hours} hours",),
        ).fetchall()

        return [dict(row) for row in rows]