from flask import Flask, request, jsonify

app = Flask(__name__)


@app.post("/api/observations")
def receive_observation():
    data = request.get_json()

    print("Received observation:")
    print(data)

    return jsonify({
        "status": "ok"
    })


if __name__ == "__main__":
    app.run(
        host="0.0.0.0",
        port=5000,
        debug=True
    )