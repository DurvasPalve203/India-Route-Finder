from flask import Flask, render_template, request, jsonify
from flask_cors import CORS
import subprocess

app = Flask(__name__)
CORS(app)  # Allow frontend (React/HTML) to talk to Flask


@app.route('/')
def home():
    return render_template('index.html')


@app.route("/find_path")
def find_path():
    start = request.args.get("start")
    end = request.args.get("end")
    algo = request.args.get("algo", "normal")  # default: normal Dijkstra

    if not start or not end:
        return jsonify({"error": "Missing start or end city"}), 400

    start = start.strip()
    end = end.strip()
    algo = algo.strip().lower()

    print(f"Received request → start={start}, end={end}, algo={algo}")

    try:
        # Run the compiled C program with algorithm argument
        result = subprocess.run(
            ["./pathfinder.exe", start, end, algo],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace"
        )

        print("\n=== STDOUT ===")
        print(result.stdout)
        print("=== STDERR ===")
        print(result.stderr)
        print("=== RETURN CODE ===", result.returncode)

        if result.returncode != 0:
            return jsonify({"error": f"Pathfinder failed: {result.stderr.strip()}"}), 500

        # ---- Parse Output ----
        output = result.stdout.strip()
        lines = [line.strip() for line in output.splitlines() if line.strip()]

        # --- BFS Output Handling ---
        if "BFS Traversal starting from" in output:
            traversal_lines = []
            path_line = ""

            for line in lines:
                if "BFS Traversal starting from" in line or line.startswith("BFS Traversal"):
                    traversal_lines.append(line)
                elif line.startswith("A route exists") or line.startswith("No direct") or "No route" in line:
                    path_line = line

            return jsonify({
                "algorithm": "BFS Traversal",
                "traversal": "\n".join(traversal_lines),
                "result": path_line,
                "output": output
            })

        # --- Dijkstra Output Parsing ---
        path = []
        distance = None

        for line in lines:
            if line.lower().startswith("path:"):
                path = [city.strip() for city in line.split(":", 1)[1].split("->")]
            elif "distance" in line.lower():
                for word in line.split():
                    if word.isdigit():
                        distance = int(word)
                        break

        # Algorithm label for frontend display
        if algo == "heap":
            algo_name = "Heap Dijkstra (Optimized)"
        elif algo == "bfs":
            algo_name = "BFS Traversal (Connectivity Check)"
        else:
            algo_name = "Normal Dijkstra"

        # Handle missing path scenario
        if not path:
            return jsonify({
                "error": "Path not found in output",
                "raw": output
            }), 500

        return jsonify({
            "path": path,
            "distance": distance,
            "algorithm": algo_name
        })

    except subprocess.TimeoutExpired:
        return jsonify({"error": "Pathfinder timed out"}), 500
    except Exception as e:
        print("Error:", e)
        return jsonify({"error": str(e)}), 500


if __name__ == "__main__":
    app.run(debug=True)
