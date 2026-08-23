from flask import Flask, jsonify, render_template, request

from database import (
    get_latest_observation,
    get_observation_history,
    initialise_database,
    insert_observation,
)

app = Flask(__name__)

initialise_database()


@app.post("/api/observations")
def receive_observation():
    data = request.get_json()

    print("Received observation:")
    print(data)

    insert_observation(data)

    return jsonify({
        "status": "ok"
    })


@app.get("/api/observations/latest")
def latest_observation():
    observation = get_latest_observation()

    if observation is None:
        return jsonify({
            "error": "No observations available"
        }), 404

    return jsonify(observation)

@app.get("/")
def dashboard():
    return render_template("dashboard.html")

@app.get("/api/observations/history")
def observation_history():
    hours = request.args.get("hours", default=24, type=int)

    if hours < 1 or hours > 720:
        return jsonify({
            "error": "hours must be between 1 and 720"
        }), 400

    observations = get_observation_history(hours)

    return jsonify(observations)

if __name__ == "__main__":
    app.run(
        host="0.0.0.0",
        port=5000,
        debug=True
    )