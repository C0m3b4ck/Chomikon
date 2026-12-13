#!/usr/bin/env bash
# pack_exercise.sh — package a szkopul/OIOI exercise into an OKI-ready zip.
#
# Produces a zip whose single top-level entry is <short_name>/ (szkopul derives
# the problem short_name from that directory). The source directory must have
# this layout:
#
#   <src>/config.yml   scoring / problem config
#   <src>/in/          test inputs    e.g. bom0a.in
#   <src>/out/         test outputs   e.g. bom0a.out
#   <src>/prog/        model solution + checker (bom.cpp, bomchk.cpp)
#   <src>/doc/         statement (bomzad.docx, bomzad.pdf)
#
# Generator files matching *gen* inside prog/ are dropped: OIOI's model-solution
# detection would otherwise compile them as extra solutions.
#
# Usage:  pack_exercise.sh <source_dir> <short_name> <output_zip>
# Example: pack_exercise.sh ~/Code/chomikon/Zima2026/bombki bom bom.zip
set -euo pipefail

PROG=${0##*/}

usage() {
    {
        echo "Usage: $PROG <source_dir> <short_name> <output_zip>"
        echo
        echo "Package a szkopul/OIOI exercise directory into an OKI-ready zip."
        echo "The zip's single top-level directory is named <short_name>."
        echo
        echo "Required source layout: config.yml  in/  out/  prog/  doc/"
        echo "Generator files (*gen*) in prog/ are excluded automatically."
        echo
        echo "Example:"
        echo "  $PROG ~/Code/chomikon/Zima2026/bombki bom bom.zip"
    } >&2
    exit "${1:-0}"
}

err()  { printf '%s: error: %s\n'   "$PROG" "$*" >&2; }
warn() { printf '%s: warning: %s\n' "$PROG" "$*" >&2; }
die()  { err "$*"; exit 1; }

# ---- arguments -----------------------------------------------------------------
case ${1:-} in -h|--help) usage 0 ;; esac
[ $# -eq 3 ] || usage 2

SRC=${1%/}
NAME=$2
OUT=$3

[ -d "$SRC" ]  || die "source directory not found: $SRC"
[ -n "$NAME" ] || die "short_name is empty"
case $NAME in
    */*|.|..|.|*..*) die "invalid short_name: $NAME" ;;
esac

out_dir=$(dirname -- "$OUT")
mkdir -p -- "$out_dir" || die "cannot create output directory: $out_dir"

# ---- required structure --------------------------------------------------------
for req in config.yml in out prog doc; do
    [ -e "$SRC/$req" ] || die "missing required entry '$req' in $SRC"
done
[ -f "$SRC/config.yml" ] || die "config.yml is not a regular file: $SRC/config.yml"
for d in in out prog doc; do
    [ -d "$SRC/$d" ] || die "required entry '$d' is not a directory: $SRC/$d"
done

in_count=$(find "$SRC/in"  -type f | wc -l)
out_count=$(find "$SRC/out" -type f | wc -l)
[ "$in_count"  -gt 0 ] || die "no test inputs in $SRC/in"
[ "$out_count" -gt 0 ] || die "no test outputs in $SRC/out"

# ---- stage ---------------------------------------------------------------------
STAGE=$(mktemp -d)
trap 'rm -rf "$STAGE"' EXIT
mkdir -p "$STAGE/$NAME"/{in,out,prog,doc}

cp -a "$SRC/config.yml" "$STAGE/$NAME/config.yml"
cp -a "$SRC/in/."  "$STAGE/$NAME/in/"
cp -a "$SRC/out/." "$STAGE/$NAME/out/"
cp -a "$SRC/doc/." "$STAGE/$NAME/doc/"

# prog/: copy everything except generator files (*gen*)
excluded=0
shopt -s nullglob dotglob
for f in "$SRC"/prog/*; do
    base=${f##*/}
    case $base in
        *gen*) warn "excluding generator prog/$base"; excluded=$((excluded + 1)); continue ;;
    esac
    cp -a "$f" "$STAGE/$NAME/prog/$base"
done
shopt -u nullglob dotglob

prog_count=$(find "$STAGE/$NAME/prog" -type f | wc -l)
[ "$prog_count" -gt 0 ] || die "prog/ produced no files to package (everything excluded?)"

# ---- convention checks (warnings only) ----------------------------------------
# every file except config.yml should be prefixed with the short name
while IFS= read -r f; do
    base=${f##*/}
    if [ "$base" != "config.yml" ]; then
        case $base in
            "$NAME"*) ;;
            *) warn "file not prefixed with '$NAME': ${f#"$STAGE/"}" ;;
        esac
    fi
done < <(find "$STAGE/$NAME" -type f)

# model solution + checker present in prog/
ls "$STAGE/$NAME/prog/$NAME".*   >/dev/null 2>&1 \
    || ls "$STAGE/$NAME/prog/$NAME"soc.* >/dev/null 2>&1 \
    || warn "no model solution in prog/ (expected $NAME.<ext> or ${NAME}soc.<ext>)"
ls "$STAGE/$NAME/prog/$NAME"chk.* >/dev/null 2>&1 \
    || warn "no checker in prog/ (expected ${NAME}chk.<ext>)"

# in/ and out/ should describe the same set of tests
in_names=$(cd "$SRC/in"  && find . -type f | sed 's|^\./||; s|\.[^.]*$||' | LC_ALL=C sort)
out_names=$(cd "$SRC/out" && find . -type f | sed 's|^\./||; s|\.[^.]*$||' | LC_ALL=C sort)
[ "$in_names" = "$out_names" ] \
    || warn "in/ and out/ test sets differ ($in_count inputs, $out_count outputs)"

# statement documents
ls "$STAGE/$NAME/doc/"*.docx >/dev/null 2>&1 || warn "no .docx statement in doc/"
ls "$STAGE/$NAME/doc/"*.pdf  >/dev/null 2>&1 || warn "no .pdf statement in doc/"

# ---- build zip (deterministic: sorted list, single top-level dir) --------------
rm -f -- "$OUT"
(
    cd "$STAGE"
    # directories must be explicit entries: sinolpack's identify() looks for
    # the top-level dir via the archive's directory list (files-only zips fail)
    find "$NAME" | LC_ALL=C sort | zip -q "$OUT" -@
) || die "zip creation failed"

# ---- report --------------------------------------------------------------------
total=$(find "$STAGE/$NAME" -type f | wc -l)
size=$(du -h -- "$OUT" | cut -f1)
printf '%s: packaged %s -> %s (%s files, %s)\n' "$PROG" "$NAME" "$OUT" "$total" "$size"
if [ "$excluded" -gt 0 ]; then
    printf '%s: note: excluded %d generator file(s) from prog/\n' "$PROG" "$excluded"
fi