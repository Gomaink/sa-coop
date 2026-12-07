#!/usr/bin/env python3

from cli_i18n import tr

import argparse
import hashlib
import json
from datetime import datetime, timezone
import shutil
import stat
import sys
import tempfile
import zipfile
from pathlib import Path, PurePosixPath



def sha256(path):
    digest = hashlib.sha256()

    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)

    return digest.hexdigest()


def create_manifest(game, archive, staging):
    files = []

    for path in sorted(staging.rglob("*")):
        if path.is_file():
            files.append({
                "path": path.relative_to(staging).as_posix(),
                "size": path.stat().st_size,
                "sha256": sha256(path),
            })

    manifest = {
        "schema_version": 1,
        "installed_at": datetime.now(timezone.utc).isoformat(),
        "archive": {
            "name": archive.name,
            "sha256": sha256(archive),
        },
        "game": {
            "executable_sha256": sha256(game / "gta_sa.exe"),
        },
        "loader": {
            "mode": "existing",
            "path": "vorbisFile.dll",
            "sha256": sha256(game / "vorbisFile.dll"),
        },
        "files": files,
    }

    target = staging / "coop" / ".sa-coop-linux.json"

    if target.exists():
        raise RuntimeError(tr('Package contains a reserved manifest'))

    target.write_text(
        json.dumps(manifest, indent=2) + "\n",
        encoding="utf-8",
    )

    print(tr('Manifest created: {0} files', len(files)))


def install(args):
    game = Path(args.game).expanduser().resolve(strict=True)
    archive = Path(args.archive).expanduser().resolve(strict=True)

    for name in (
        "gta_sa.exe",
        "models/gta3.img",
        "vorbisFile.dll",
    ):
        if not (game / name).is_file():
            raise RuntimeError(tr('Missing game file: {0}', name))

    existing_names = {
        item.name.casefold(): item
        for item in game.iterdir()
    }

    for name in ("coop", "coop.asi"):
        target = game / name
        if name.casefold() in existing_names:
            raise RuntimeError(
                tr('Existing installation detected: {0}', target)
            )

    if not args.existing_loader:
        raise RuntimeError(
            tr('Confirm a working ASI loader with --existing-loader')
        )

    print(tr('Game: {0}', game))
    print(tr('Archive: {0}', archive))
    print(tr('ASI loader: preserve existing vorbisFile.dll'))

    with zipfile.ZipFile(archive) as package:
        selected = []
        seen = set()
        nodes = {}

        for entry in package.infolist():
            name = entry.filename
            path = PurePosixPath(name)

            if path.is_absolute() or ".." in path.parts:
                raise RuntimeError(tr('Unsafe archive path: {0}', name))

            if "\\" in name or ":" in name:
                raise RuntimeError(tr('Unsafe archive path: {0}', name))

            if not (
                name == "coop.asi"
                or name.startswith("coop/")
            ):
                continue

            canonical = path.as_posix()

            if entry.is_dir():
                canonical += "/"

            if name != canonical:
                raise RuntimeError(
                    tr('Noncanonical archive path: {0}', name)
                )

            folded = path.as_posix().casefold()
            reserved = "coop/.sa-coop-linux.json"

            if (
                folded == reserved
                or folded.startswith(reserved + "/")
            ):
                raise RuntimeError(
                    tr('Reserved manifest path: {0}', name)
                )

            for index in range(1, len(path.parts) + 1):
                node = PurePosixPath(*path.parts[:index])
                spelling = node.as_posix()
                key = spelling.casefold()

                is_directory = (
                    index < len(path.parts)
                    or entry.is_dir()
                )

                value = (spelling, is_directory)

                if key in nodes and nodes[key] != value:
                    raise RuntimeError(
                        tr('Archive path conflict: {0}', spelling)
                    )

                nodes[key] = value

            mode = entry.external_attr >> 16

            if stat.S_ISLNK(mode):
                raise RuntimeError(tr('Symbolic link rejected: {0}', name))

            key = str(path).casefold()

            if key in seen:
                raise RuntimeError(tr('Duplicate archive entry: {0}', name))

            seen.add(key)
            selected.append(entry)

        files = {
            entry.filename
            for entry in selected
            if not entry.is_dir()
        }

        required = {
            "coop.asi",
            "coop/coop-server.exe",
        }

        if not required.issubset(files):
            raise RuntimeError(tr('Incomplete SA:COOP package'))

        size = sum(entry.file_size for entry in selected)

        print(tr('Archive entries: {0}', len(selected)))
        print(tr('Install size: {0:.1f} MiB', size / 1024 ** 2))

        if not args.apply:
            print(tr('Dry run successful. No files modified.'))
            return

        if shutil.disk_usage(game).free < size:
            raise RuntimeError(tr('Insufficient disk space'))

        with tempfile.TemporaryDirectory(
            prefix=".sa-coop-install-",
            dir=game,
        ) as temporary:
            staging = Path(temporary)

            for entry in selected:
                package.extract(entry, staging)

            create_manifest(game, archive, staging)

            created = []

            try:
                for name in ("coop", "coop.asi"):
                    target = game / name

                    if target.exists() or target.is_symlink():
                        raise RuntimeError(
                            tr('Destination already exists: {0}', target)
                        )

                    (staging / name).rename(target)
                    created.append(target)

            except Exception:
                for target in reversed(created):
                    target.rename(staging / target.name)
                raise

    print(tr('SA:COOP installed successfully.'))
    print(tr('Existing ASI loader preserved.'))


def main():
    parser = argparse.ArgumentParser(
        description=tr('SA:COOP Linux installer')
    )

    parser.add_argument("--game", required=True)
    parser.add_argument("--archive", required=True)
    parser.add_argument("--existing-loader", action="store_true")
    parser.add_argument("--apply", action="store_true")

    try:
        install(parser.parse_args())
    except (OSError, RuntimeError, zipfile.BadZipFile) as error:
        print(tr('Error: {0}', error), file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
