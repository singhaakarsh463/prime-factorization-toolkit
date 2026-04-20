from flask import Flask, request, jsonify, send_from_directory
import subprocess
import os
import sys

app = Flask(__name__, static_folder='static')

# Path to compiled C++ binary
BINARY = os.path.join(os.path.dirname(__file__), 'prime_engine')
if sys.platform == 'win32':
    BINARY += '.exe'


def run_engine(*args):
    """Run the C++ binary with given args and parse key:value output."""
    try:
        result = subprocess.run(
            [BINARY] + list(args),
            capture_output=True, text=True, timeout=10
        )
        output = result.stdout.strip()
        data = {}
        for line in output.splitlines():
            if ':' in line:
                key, _, val = line.partition(':')
                data[key] = val
        if 'ERROR' in data:
            return None, data['ERROR']
        return data, None
    except FileNotFoundError:
        return None, 'C++ binary not found. Please compile first (see README).'
    except subprocess.TimeoutExpired:
        return None, 'Computation timed out (input too large).'
    except Exception as e:
        return None, str(e)


@app.route('/')
def index():
    return send_from_directory('static', 'index.html')


@app.route('/api/analyze', methods=['POST'])
def analyze():
    body = request.get_json()
    n = str(body.get('number', ''))
    if not n.lstrip('-').isdigit():
        return jsonify({'error': 'Invalid number'}), 400
    data, err = run_engine('analyze', n)
    if err:
        return jsonify({'error': err}), 500
    return jsonify({
        'number': int(data.get('NUMBER', n)),
        'is_prime': data.get('IS_PRIME') == 'yes',
        'factor_count': int(data.get('FACTOR_COUNT', 0)),
        'factors': data.get('FACTORS', '').split(',') if data.get('FACTORS') else [],
        'prime_factorization': data.get('PRIME_FACTORIZATION', ''),
        'largest_prime_factor': int(data.get('LARGEST_PRIME_FACTOR', 0)),
        'is_perfect': data.get('IS_PERFECT') == 'yes',
        'is_abundant': data.get('IS_ABUNDANT') == 'yes',
        'euler_totient': int(data.get('EULER_TOTIENT', 0)),
    })


@app.route('/api/range', methods=['POST'])
def prime_range():
    body = request.get_json()
    lo = str(body.get('lo', ''))
    hi = str(body.get('hi', ''))
    if not lo.isdigit() or not hi.isdigit():
        return jsonify({'error': 'Invalid range'}), 400
    if int(hi) > 10_000_000:
        return jsonify({'error': 'Range too large (max 10,000,000)'}), 400
    data, err = run_engine('range', lo, hi)
    if err:
        return jsonify({'error': err}), 500
    primes_raw = data.get('PRIMES', '')
    primes = [int(x) for x in primes_raw.split(',') if x] if primes_raw else []
    return jsonify({
        'range': data.get('RANGE', f'{lo}-{hi}'),
        'count': int(data.get('COUNT', 0)),
        'primes': primes,
    })


@app.route('/api/factors', methods=['POST'])
def factors():
    body = request.get_json()
    n = str(body.get('number', ''))
    if not n.lstrip('-').isdigit():
        return jsonify({'error': 'Invalid number'}), 400
    data, err = run_engine('factors', n)
    if err:
        return jsonify({'error': err}), 500
    return jsonify({
        'number': int(data.get('NUMBER', n)),
        'factor_count': int(data.get('FACTOR_COUNT', 0)),
        'factors': data.get('FACTORS', '').split(',') if data.get('FACTORS') else [],
    })


@app.route('/api/factorize', methods=['POST'])
def factorize():
    body = request.get_json()
    n = str(body.get('number', ''))
    if not n.lstrip('-').isdigit():
        return jsonify({'error': 'Invalid number'}), 400
    data, err = run_engine('factorize', n)
    if err:
        return jsonify({'error': err}), 500
    return jsonify({
        'number': int(data.get('NUMBER', n)),
        'prime_factorization': data.get('PRIME_FACTORIZATION', ''),
        'largest_prime_factor': int(data.get('LARGEST_PRIME_FACTOR', 0)),
    })


if __name__ == '__main__':
    print("\n╔══════════════════════════════════════╗")
    print("║  Prime Toolkit Server  →  port 5000  ║")
    print("╚══════════════════════════════════════╝")
    print("  Open: http://localhost:5000\n")
    app.run(debug=False, port=5000)
