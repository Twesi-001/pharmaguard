"""
PharmaGuard Flask backend.

Setup:
  pip install flask mysql-connector-python
  mysql -u root -p < schema.sql        # creates the database + table
  python app.py                        # starts the server on port 5000

Then find your machine's local IP (ipconfig / ifconfig) and put it
into `serverUrl` in the ESP32 physical sketch, e.g. http://192.168.1.100:5000/api/readings
"""

from flask import Flask, request, jsonify, render_template # type: ignore
import mysql.connector # type: ignore

app = Flask(__name__)

DB_CONFIG = {
    "host": "localhost",
    "user": "root",
    "password": "Peacebewithyouall@2023!1",   # <-- change to your MySQL password
    "database": "pharmaguard",
}

TEMP_THRESHOLD = 30.0


def get_db():
    return mysql.connector.connect(**DB_CONFIG)


@app.route("/api/readings", methods=["POST"])
def add_reading():
    try:
        data = request.get_json(force=True)
        temperature = data.get("temperature")
        humidity = data.get("humidity")
        status = data.get("status", "NORMAL")

        if temperature is None or humidity is None:
            return jsonify({"error": "temperature and humidity are required"}), 400

        conn = get_db()
        cursor = conn.cursor()
        cursor.execute(
            "INSERT INTO readings (temperature, humidity, status) VALUES (%s, %s, %s)",
            (temperature, humidity, status),
        )
        conn.commit()
        cursor.close()
        conn.close()

        return jsonify({"message": "Reading stored"}), 201
    except mysql.connector.Error as e:
        return jsonify({"error": f"Database error: {e}"}), 500
    except Exception as e:
        return jsonify({"error": f"Server error: {e}"}), 500


@app.route("/api/readings/latest", methods=["GET"])
def get_latest():
    try:
        conn = get_db()
        cursor = conn.cursor(dictionary=True)
        cursor.execute("SELECT * FROM readings ORDER BY created_at DESC LIMIT 1")
        latest = cursor.fetchone()
        cursor.close()
        conn.close()
        return jsonify(latest or {})
    except mysql.connector.Error as e:
        return jsonify({"error": f"Database error: {e}"}), 500
    except Exception as e:
        return jsonify({"error": f"Server error: {e}"}), 500


@app.route("/api/readings/history", methods=["GET"])
def get_history():
    try:
        conn = get_db()
        cursor = conn.cursor(dictionary=True)
        cursor.execute("SELECT * FROM readings ORDER BY created_at DESC LIMIT 20")
        rows = cursor.fetchall()
        cursor.close()
        conn.close()
        return jsonify(rows)
    except mysql.connector.Error as e:
        return jsonify({"error": f"Database error: {e}"}), 500
    except Exception as e:
        return jsonify({"error": f"Server error: {e}"}), 500


@app.route("/")
def dashboard():
    return render_template("dashboard.html")


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
