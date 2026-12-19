#!/bin/sh
# Make a new signing key for the X35S's System Update, in place of the one
# the repository came with.
#
#   scripts/new-key.sh <zyperos checkout> [<where to keep the private key>]
#
# Writes the private key (default: ./update-signing-key.pem, which .gitignore
# keeps out of the repository) and its public half into keys/, removing the
# public key that was there. Then: commit keys/, put the private key's text
# in the repository's secret UPDATE_SIGNING_KEY, and keep a copy somewhere
# safe. A handheld trusts only the keys of the image it was written with: a
# card written before the change takes no update signed by the new key, and
# needs writing again once.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
ZY=${1:?usage: new-key.sh <zyperos checkout> [private key file]}
KEY=${2:-$HERE/update-signing-key.pem}
[ -f "$ZY/tools/update-key.sh" ] || { echo "new-key: $ZY is not a ZyperOS checkout" >&2; exit 1; }
mkdir -p "$HERE/keys"
rm -f "$HERE"/keys/*.pem
ZYPEROS_UPDATE_KEYS=$HERE/keys sh "$ZY/tools/update-key.sh" new "$KEY"
