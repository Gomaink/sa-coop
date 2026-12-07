#!/usr/bin/env python3

from cli_i18n import tr

import argparse
import json
import sys
from pathlib import Path

from install import sha256


def main():
    parser = argparse.ArgumentParser(
        description=tr('Verify SA:COOP Linux installation')
    )

    parser.add_argument("--game", required=True)
    args = parser.parse_args()

    try:
        game = Path(args.game).expanduser().resolve(strict=True)
        manifest_path = game / "coop" / ".sa-coop-linux.json"

        manifest = json.loads(
            manifest_path.read_text(encoding="utf-8")
        )

        if manifest["schema_version"] != 1:
            raise RuntimeError(tr('Unsupported manifest version'))

        entries = list(manifest["files"])

        entries.extend([
            {
                "path": "gta_sa.exe",
                "sha256": manifest["game"]["executable_sha256"],
            },
            manifest["loader"],
        ])

        errors = 0

        for entry in entries:
            target = (game / entry["path"]).resolve()

            if not target.is_relative_to(game):
                print(tr('UNSAFE: {0}', entry['path']))
                errors += 1
                continue

            if not target.is_file():
                print(tr('MISSING: {0}', entry['path']))
                errors += 1
                continue

            if sha256(target) != entry["sha256"]:
                print(tr('MODIFIED: {0}', entry['path']))
                errors += 1

        print(tr('Files checked: {0}', len(entries)))
        print(tr('Integrity failures: {0}', errors))

        if errors:
            return 1

        print(tr('Installation integrity verified.'))
        return 0

    except (OSError, ValueError, KeyError, RuntimeError) as error:
        print(tr('Error: {0}', error), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
