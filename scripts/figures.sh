#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd -- "${SCRIPT_DIR}/.." && pwd)"
PLOT_SCRIPT="${REPO_ROOT}/analysis/src/plot_benchmark.py"
DEFAULT_CSV="${REPO_ROOT}/results/raw/benchmark_results.csv"

if [[ "$#" -gt 1 ]]; then
  echo "Usage: bash scripts/figures.sh [raw-benchmark.csv]" >&2
  exit 2
fi

CSV_PATH="${1:-${DEFAULT_CSV}}"
if [[ "${CSV_PATH}" != /* && ! "${CSV_PATH}" =~ ^[A-Za-z]:[/\\] ]]; then
  CSV_PATH="${REPO_ROOT}/${CSV_PATH}"
fi
if [[ ! -f "${CSV_PATH}" ]]; then
  echo "Raw CSV not found: ${CSV_PATH}" >&2
  exit 1
fi

if command -v python3 >/dev/null 2>&1; then
  PYTHON="python3"
elif command -v python >/dev/null 2>&1; then
  PYTHON="python"
else
  echo "Python 3 was not found. Install Python and add it to PATH." >&2
  exit 1
fi

if ! "${PYTHON}" -c 'import matplotlib, numpy' >/dev/null 2>&1; then
  echo "Missing Python packages. Install them with: python -m pip install numpy matplotlib" >&2
  exit 1
fi

exec "${PYTHON}" "${PLOT_SCRIPT}" "${CSV_PATH}"
