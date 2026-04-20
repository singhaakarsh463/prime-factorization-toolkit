# Prime Number & Factorization Toolkit
### Advanced Number Theory — C++ Backend + Flask Web UI

---

## What This Project Does

Give it a **number** or a **range** and it tells you:

| Feature | Description |
|---|---|
| Primality Check | Is the number prime? (Trial Division, O√n) |
| All Factors | Every divisor of n |
| Prime Factorization | Unique prime product form (e.g. 2² × 3 × 5) |
| Largest Prime Factor | The biggest prime that divides n |
| Perfect / Abundant | Sum-of-divisors classification |
| Euler Totient φ(n) | Count of integers ≤ n coprime to n |
| Primes in Range | All primes between lo and hi (Sieve of Eratosthenes) |
| Prime Density | % of numbers in range that are prime |

---

## Project Structure

```
prime_toolkit/
├── prime_backend.cpp   ← C++ engine (all algorithms)
├── app.py              ← Flask web server
├── static/
│   └── index.html      ← Frontend UI
└── README.md
```

---

## Setup & Run (One Time)

### Step 1 — Compile the C++ engine

**Linux / macOS:**
```bash
g++ -O2 -o prime_engine prime_backend.cpp -lm
```

**Windows (MinGW):**
```bash
g++ -O2 -o prime_engine.exe prime_backend.cpp
```

### Step 2 — Install Flask (Python 3 required)

```bash
pip install flask
```

### Step 3 — Run the server

```bash
python app.py
```

### Step 4 — Open in browser

```
http://localhost:5000
```

---

## Algorithms Used

| Algorithm | Time Complexity | Used For |
|---|---|---|
| Trial Division | O(√n) | Primality, factorization |
| Sieve of Eratosthenes | O(n log log n) | Primes in range |
| Euler Totient | O(√n) | φ(n) computation |
| Divisor Enumeration | O(√n) | Finding all factors |

---

## Viva One-Liner

> "This project takes a number or range as input and outputs mathematical properties like primality, factors, prime factorization, Euler's totient, and prime distribution using efficient algorithms like Trial Division and the Sieve of Eratosthenes, implemented in C++ with a Flask-based web interface."

---

## Example Outputs

**Analyze 360:**
- Not prime (composite)
- Factors: 1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 18, 20, 24, 30, 36, 40, 45, 60, 72, 90, 120, 180, 360
- Prime Factorization: 2³ × 3² × 5
- Euler Totient φ(360) = 96

**Primes in 1–50:**
- 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
- Count: 15, Density: 30%
