#!/usr/bin/env python3

from cli_i18n import tr

import argparse
import json
import sys
import tempfile
from pathlib import Path


ITEMS = ("coop.asi", "coop")


def exists(path):
    return path.exists() or path.is_symlink()


def validate_installation(root):
    for name in ITEMS:
        target = root / name

        if not target.exists() or target.is_symlink():
            raise RuntimeError(tr('Invalid installation item: {0}', target))

    manifest = root / "coop" / ".sa-coop-linux.json"

    if manifest.is_symlink() or not manifest.is_file():
        raise RuntimeError(tr('Managed installation manifest not found'))

    data = json.loads(manifest.read_text(encoding="utf-8"))

    if data.get("schema_version") != 1:
        raise RuntimeError(tr('Unsupported manifest schema'))


def move_installation(source, destination):
    for name in ITEMS:
        if exists(destination / name):
            raise RuntimeError(tr('Destination already exists: {0}', name))

    moved = []

    try:
        for name in ITEMS:
            (source / name).rename(destination / name)
            moved.append(name)

    except Exception:
        for name in reversed(moved):
            (destination / name).rename(source / name)
        raise


def main():
    parser = argparse.ArgumentParser(
        description=tr('Reversible SA:COOP uninstaller')
    )

    parser.add_argument("--game", required=True)
    parser.add_argument("--restore", metavar="BACKUP")
    parser.add_argument("--apply", action="store_true")

    args = parser.parse_args()

    try:
        game = Path(args.game).expanduser().resolve(strict=True)

        if not (game / "gta_sa.exe").is_file():
            raise RuntimeError(tr('GTA executable not found'))

        backups = game / ".sa-coop-backups"

        if backups.is_symlink():
            raise RuntimeError(tr('Unsafe backup directory'))

        if args.restore:
            name = args.restore

            if Path(name).name != name or not name.startswith("backup-"):
                raise RuntimeError(tr('Invalid backup name'))

            source = backups / name

            if source.is_symlink() or not source.is_dir():
                raise RuntimeError(tr('Backup not found'))

            validate_installation(source)

            for item in ITEMS:
                if exists(game / item):
                    raise RuntimeError(
                        tr('Restore destination already exists: {0}', item)
                    )

            print(tr('Restore from: {0}', source))

            if not args.apply:
                print(tr('Dry run successful. No files modified.'))
                return 0

            move_installation(source, game)
            print(tr('SA:COOP restored successfully.'))
            return 0

        validate_installation(game)

        print(tr('Game: {0}', game))
        print(tr('Will move coop.asi and coop/ into a backup.'))
        print(tr('Game files and ASI loader will be preserved.'))
        print(tr('Profiles, saves and settings will remain in backup.'))

        if not args.apply:
            print(tr('Dry run successful. No files modified.'))
            return 0

        backups.mkdir(exist_ok=True)

        backup = Path(tempfile.mkdtemp(
            prefix="backup-",
            dir=backups,
        ))

        move_installation(game, backup)

        print(tr('SA:COOP uninstalled successfully.'))
        print(tr('Backup: {0}', backup))
        print(tr('Backup ID: {0}', backup.name))
        return 0

    except (OSError, RuntimeError, ValueError) as error:
        print(tr('Error: {0}', error), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
