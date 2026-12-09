#!/bin/sh
# tools/std-bootstrap.sh -- thin entry: materialize the pinned std packages (cx/core mem stream sys text)
# into the content cache and copy them in as real files (default; seed/ident.c does not walk symlinked
# directories, so the root identity needs real files), for a checkout that has no cx/<pkg> yet.
#
#   sh tools/std-bootstrap.sh [--pkgs DIR] [--cache DIR] [--scope S] [--link]
#
# tools/std-materialize.cx needs std itself, so it is compiled once against a throwaway export of the
# cx-pkgs checkout (git archive of its HEAD, no clone or worktree). That export only builds the tool;
# what lands in cx/<pkg> is the pinned commit, re-hashed against build/ext-package-files/<pkg>.tsv.
# --pkgs is an explicit source checkout; only legacy invocations use the environment and local lookup.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
pk=${UNISACC_CXPKGS:-}
if [ "${1-}" = --pkgs ]; then
    if [ "$#" -lt 2 ] || [ -z "$2" ]; then
        printf '%s\n' 'usage: std-bootstrap.sh --pkgs DIR [--cache DIR] [--scope S] [--link]' >&2
        exit 2
    fi
    pk=$2
    shift 2
fi
if [ -z "$pk" ]; then
    pk="$root/../cx-pkgs"
    [ -e "$pk/.git" ] || pk="${HOME:-/nonexistent}/repos/cx-pkgs"
fi
if [ ! -e "$pk/.git" ]; then
    printf 'STD_MAT\tREFUSE\treason=cx-pkgs-missing\tpackage=-\tdetail=provide --pkgs DIR or UNISACC_CXPKGS pointing to a cx-pkgs git checkout\n'
    exit 1
fi
# Only the bootstrap child needs a different repository context.
git_local_env=$(git rev-parse --local-env-vars)
unset $git_local_env GIT_NAMESPACE GIT_QUARANTINE_PATH GIT_CONFIG_COUNT
boot=$(mktemp -d "${TMPDIR:-/tmp}/std-boot.XXXXXX")
trap 'rm -rf "$boot"' EXIT
run_t() { s=$1; shift; if command -v timeout >/dev/null 2>&1; then timeout "$s" "$@"; elif command -v gtimeout >/dev/null 2>&1; then gtimeout "$s" "$@"; else "$@"; fi; }
run_t 60 git -c core.autocrlf=false -c core.eol=lf --no-replace-objects -C "$pk" archive HEAD cxroot.tsv | tar -x -C "$boot"
awk -F'\t' 'NR>1 && $4 ~ /^std\// {print $4}' "$root/build/ext-package-pins.tsv" | while read -r up; do mkdir -p "$boot/$up"; done
awk -F'\t' 'NR>1 && $4 ~ /^std\// {print $3 "\t" $4}' "$root/build/ext-package-pins.tsv" | while IFS="$(printf '\t')" read -r rev up; do
    run_t 60 git -c core.autocrlf=false -c core.eol=lf --no-replace-objects -C "$pk" archive "$rev" "$up" | tar -x -C "$boot"
done
cp "$root/tools/std-materialize.cx" "$boot/std-materialize.cx"
mkdir -p "$boot/cxlib"
cp "$root/tools/cxlib/gitenv.cx" "$boot/cxlib/gitenv.cx"
mode=--copy
for a in "$@"; do [ "$a" = --link ] && mode=--link; done
launcher="${UNISACC_LAUNCHER:-$root/unisacc.com}"
case "$(uname -s 2>/dev/null || echo)" in
    MINGW*|MSYS*|CYGWIN*) run_t 85 "$launcher" "$boot/std-materialize.cx" -- materialize --root "$root" --cxpkgs "$pk" "$mode" "$@" ;;
    *) run_t 85 sh "$launcher" "$boot/std-materialize.cx" -- materialize --root "$root" --cxpkgs "$pk" "$mode" "$@" ;;
esac
