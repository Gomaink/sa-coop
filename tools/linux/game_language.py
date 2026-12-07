#!/usr/bin/env python3

from cli_i18n import tr

import json
import os
import stat
import sys
import tempfile
from pathlib import Path


def synchronize(game, language):
    if language not in {"ru", "en", "pt-BR"}:
        raise RuntimeError(tr('Unsupported language'))

    if os.environ.get("SACOOP_CONFIG"):
        raise RuntimeError(tr('Custom SACOOP_CONFIG is active'))

    coop = game / "coop"
    config = coop / "coop.ini"
    manifest = coop / ".sa-coop-linux.json"

    if coop.is_symlink() or config.is_symlink():
        raise RuntimeError(tr('Unsafe configuration path'))

    if not config.exists():
        print(tr('Language sync: start the game once to generate coop.ini.'))
        return

    if not config.is_file():
        raise RuntimeError(tr('Invalid configuration file'))

    if manifest.is_symlink():
        raise RuntimeError("Unsafe manifest path")

    if manifest.exists():
        data = json.loads(manifest.read_text(encoding="utf-8"))

        if any(
            item["path"].casefold() == "coop/coop.ini"
            for item in data["files"]
        ):
            raise RuntimeError(tr('Configuration is a managed package file'))

    original = config.read_bytes()
    text = original.decode("utf-8-sig")
    bom = original.startswith(b"\xef\xbb\xbf")
    newline = "\r\n" if "\r\n" in text else "\n"

    lines = text.splitlines(keepends=True)

    section = ""
    player_section = None
    found = False

    for index, line in enumerate(lines):
        stripped = line.strip()

        if stripped.startswith("[") and stripped.endswith("]"):
            section = stripped[1:-1].strip().casefold()

            if section == "player":
                player_section = index

            continue

        if section != "player" or stripped.startswith((";", "#")):
            continue

        key, separator, value = stripped.partition("=")

        if separator and key.strip().casefold() == "language":
            ending = line[len(line.rstrip("\r\n")):]
            lines[index] = f"language = {language}{ending}"
            found = True

    if not found:
        if player_section is None:
            if lines and not lines[-1].endswith("\n"):
                lines[-1] += newline

            lines.extend([
                newline,
                "[player]" + newline,
                f"language = {language}" + newline
            ])
        else:
            if not lines[player_section].endswith("\n"):
                lines[player_section] += newline

            lines.insert(
                player_section + 1,
                f"language = {language}" + newline
            )

    result = "".join(lines).encode(
        "utf-8-sig" if bom else "utf-8"
    )

    if result == original:
        print(tr('Game language already synchronized: {0}', language))
        return

    fd, temporary = tempfile.mkstemp(
        prefix=".coop-language-",
        dir=coop
    )

    try:
        with os.fdopen(fd, "wb") as stream:
            os.fchmod(
                stream.fileno(),
                stat.S_IMODE(config.stat().st_mode)
            )

            stream.write(result)
            stream.flush()
            os.fsync(stream.fileno())

        os.replace(temporary, config)

    finally:
        Path(temporary).unlink(missing_ok=True)

    print(tr('Game language synchronized: {0}', language))


if __name__ == "__main__":
    try:
        synchronize(Path(sys.argv[1]).resolve(), sys.argv[2])
    except (OSError, ValueError, RuntimeError, KeyError) as error:
        print(tr('Language sync error: {0}', error), file=sys.stderr)
        sys.exit(1)
