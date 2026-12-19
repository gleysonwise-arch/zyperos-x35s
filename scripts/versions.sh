#!/bin/sh
# Which ZyperOS release to build and what the X35S's release is called.
# Prints three lines for a shell to read (eval "$(scripts/versions.sh)"):
#   TAG=v1.1.2         ZyperOS's tag
#   UPVER=1.1.2        its version
#   VERSION=1.1.200    this port's release (1.1.201 for a fix of the port)
# UPSTREAM_TAG in the environment wins over config.env's, for a manual run.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
want=${UPSTREAM_TAG:-}
. "$HERE/config.env"
[ -z "$want" ] || UPSTREAM_TAG=$want
die() { echo "versions: $*" >&2; exit 1; }

TAG=$UPSTREAM_TAG
if [ "$TAG" = latest ]; then
	# GitHub's "latest" release: never a pre-release, so never a release
	# candidate or ZyperOS's cores release
	api=https://api.github.com/repos/$UPSTREAM_REPO/releases/latest
	if [ -n "${GH_TOKEN:-}" ]; then
		json=$(curl -fsSL -H "Authorization: Bearer $GH_TOKEN" -H 'Accept: application/vnd.github+json' "$api")
	else
		json=$(curl -fsSL -H 'Accept: application/vnd.github+json' "$api")
	fi
	TAG=$(printf '%s' "$json" | python3 -c 'import json,sys; print(json.load(sys.stdin)["tag_name"])')
fi
case $TAG in
v[0-9]*.[0-9]*.[0-9]*) ;;
*) die "$TAG is not a ZyperOS version tag (v1.2.3)" ;;
esac
case $TAG in *-*) die "$TAG is a test release: System Update's Stable channel takes none" ;; esac
UPVER=${TAG#v}

# Not older than the oldest this port is known to apply to
oldest=$(printf '%s\n%s\n' "$MIN_UPSTREAM" "$UPVER" | sort -V | head -n 1)
[ "$oldest" = "$MIN_UPSTREAM" ] || die "ZyperOS $UPVER is older than $MIN_UPSTREAM, the oldest this port applies to"

# The X35S's version: ZyperOS's a.b.c as a.b.(c x 100 + the port's revision),
# so 1.1.2 is 1.1.200 and a fix of the port for it 1.1.201. ZyperOS's tools
# and System Update take three numbers and nothing after them (a suffix is a
# test build, which the Stable channel refuses), and every release here must
# be newer than the last: ZyperOS's 1.1.3 is 1.1.300, after any 1.1.2xx.
REV=0
if [ "${PORT_REV:-0}" != 0 ] && { [ -z "${PORT_REV_FOR:-}" ] || [ "$PORT_REV_FOR" = "$UPVER" ]; }; then
	REV=$PORT_REV
fi
case $REV in ''|*[!0-9]*) die "PORT_REV $REV is not a number" ;; esac
[ "$REV" -lt 100 ] || die "PORT_REV $REV: 99 at most"
major=${UPVER%%.*}; rest=${UPVER#*.}; minor=${rest%%.*}; patch=${rest#*.}
case $patch in ''|*[!0-9]*) die "$UPVER is not a.b.c" ;; esac
VERSION=$major.$minor.$((patch * 100 + REV))
printf 'TAG=%s\nUPVER=%s\nVERSION=%s\n' "$TAG" "$UPVER" "$VERSION"
