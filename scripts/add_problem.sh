#!/usr/bin/env bash
# add_problem.sh — add a problem package to the local OIOI test stack.
#
# The single argument is the package file: a zip (or another archive format
# OIOIOI recognizes - the sinol/szkopul layout with one top-level directory
# containing in/ and out/). The file is copied into the web container and
# imported with `manage.py addproblem`; the package format is detected
# automatically from its contents.
#
# Note: importing always creates a NEW problem. Re-running the script with
# the same package adds a duplicate - remove the old one first (admin panel
# or database) when iterating on a problem.
#
# Usage:  add_problem.sh <package.zip>
# Example: add_problem.sh ../Zima2026/Zima2026_Paczki_ZIP/bom.zip
#
# Environment:
#   OIOIOI_TEST_DIR  stack directory with docker-compose-dev.yml
#                    (default: OIOIOI_test next to this script)
set -euo pipefail

PROG=${0##*/}

usage() { printf 'usage: %s <package.zip>\n' "$PROG" >&2; exit "${1:-2}"; }
err()  { printf '%s: error: %s\n'   "$PROG" "$*" >&2; }
die()  { err "$*"; exit 1; }

# ---- arguments -----------------------------------------------------------------
case ${1:-} in -h|--help) usage 0 ;; esac
[ $# -eq 1 ] || usage 2
PKG=$1
[ -f "$PKG" ] || die "file not found: $PKG"

# ---- stack ----------------------------------------------------------------------
HERE=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
STACK=${OIOIOI_TEST_DIR:-$HERE/../OIOIOI_test}
COMPOSE=$STACK/docker-compose-dev.yml
[ -f "$COMPOSE" ] || die "test stack not found at $STACK (set OIOIOI_TEST_DIR)"

# run_oioi.sh interpolates OIOIOI_UID into the compose file; set it to keep
# docker compose from printing warnings.
export OIOIOI_UID=${OIOIOI_UID:-$(id -u)}

docker compose -f "$COMPOSE" ps --status running --services 2>/dev/null | grep -qx web \
    || die "the test stack is not running - start it first: $STACK/run_oioi.sh"

# ---- import ---------------------------------------------------------------------
BASE=$(basename -- "$PKG")
REMOTE="/tmp/${PROG%.sh}_$$.${BASE##*.}"
ERRLOG=$(mktemp)
trap 'rm -f "$ERRLOG"' EXIT

echo "==> Copying $PKG to the web container..."
docker compose -f "$COMPOSE" cp "$PKG" "web:$REMOTE"

echo "==> Importing (unpacking, compiling solutions and checkers)..."
# addproblem prints the new problem id as the last stdout line; compilation
# subprocesses may write unrelated noise (e.g. "Settled for protocol ...")
# to the same stream, so keep only bare numeric lines.
if ! ID=$(docker compose -f "$COMPOSE" exec -T web python manage.py addproblem "$REMOTE" 2>"$ERRLOG" | grep -E '^[0-9]+$' | tail -n 1); then
    cat "$ERRLOG" >&2
    docker compose -f "$COMPOSE" exec -T web rm -f "$REMOTE" || true
    die "addproblem failed - see the log above"
fi

docker compose -f "$COMPOSE" exec -T web rm -f "$REMOTE" || true

echo "==> Added problem id ${ID:-?}"
echo "==> Problem set: http://localhost:8000/problemset/"