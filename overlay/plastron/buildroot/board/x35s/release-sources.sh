# What a release's sources carry of this board that Buildroot's legal-info
# cannot: its boot loader is a binary (board/x35s/bootloader/README.md says
# where its source is).
mkdir -p "$SOURCES/x35s-bootloader"
cp /src/buildroot/board/x35s/bootloader/README.md "$SOURCES/x35s-bootloader/"
