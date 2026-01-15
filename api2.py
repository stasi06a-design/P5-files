from flask import Flask, request, jsonify

app = Flask(__name__)

# Store the latest data in memory
latest_data = None

@app.after_request
def add_cors_headers(response):
    response.headers['Access-Control-Allow-Origin'] = '*'
    response.headers['Access-Control-Allow-Headers'] = 'Content-Type'
    response.headers['Access-Control-Allow-Methods'] = 'GET, POST, OPTIONS'
    return response

@app.route('/telemetry', methods=['POST'])
def telemetry():
    global latest_data
    
    # Receive and store the data
    latest_data = request.get_json()
    return jsonify({"status": "success", "message": "Data received"}), 201

@app.route('/telemetry/latest', methods=['GET'])
def latest_telemetry():
    global latest_data
    
    if latest_data:
        return jsonify(latest_data)
    else:
        return jsonify({"message": "No data received yet"}), 404

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)
