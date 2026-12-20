#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Job Meulenbeld

import argparse
import hashlib
import re
import shutil
import sys
import tarfile
import tempfile
import tomllib

from pathlib import Path
from typing import Any
from urllib.parse import urlparse
from urllib.request import urlopen


PROJECT_ROOT = Path(__file__).resolve().parent.parent
EXTERNAL_DIR = PROJECT_ROOT / "external"
CACHE_DIR = EXTERNAL_DIR / "cache"
SOURCE_DIR = EXTERNAL_DIR / "sources"


def load_dependency(path: str | Path) -> dict[str, Any]:
    """Load a TOML dependency definition."""
    with open(path, "rb") as file:
        return tomllib.load(file)


def validate_dependency(data: dict[str, Any]) -> None:
    """Validate the structure and values of a dependency definition."""
    required_fields = ("name", "version", "url", "sha256")

    for field in required_fields:
        if field not in data:
            raise ValueError(f"Missing required field: {field}")

        if not isinstance(data[field], str):
            raise ValueError(f"{field} must be a string.")

        if not data[field].strip():
            raise ValueError(f"{field} must not be empty.")

    if re.fullmatch(r"[a-z0-9][a-z0-9_-]*", data["name"]) is None:
        raise ValueError("Invalid dependency name format.")

    if re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._+-]*", data["version"]) is None:
        raise ValueError("Invalid dependency version format.")

    url = urlparse(data["url"])

    if url.scheme != "https" or not url.hostname:
        raise ValueError("Dependency URL must use HTTPS.")

    if re.fullmatch(r"[0-9a-fA-F]{64}", data["sha256"]) is None:
        raise ValueError("Invalid SHA-256 checksum format.")


def verify_archive(path: Path, expected: str) -> None:
    """Verify an archive against its expected SHA-256 digest."""
    with path.open("rb") as file:
        actual = hashlib.file_digest(file, "sha256").hexdigest()

    if actual != expected.lower():
        raise ValueError(
            f"Checksum mismatch: {path.name}\n"
            f"Expected: {expected}\n"
            f"Actual:   {actual}"
        )

    print(f"Verified: {path.name}")


def acquire_archive(data: dict[str, Any]) -> Path:
    """Acquire and verify an upstream source archive."""
    CACHE_DIR.mkdir(parents=True, exist_ok=True)

    filename = Path(urlparse(data["url"]).path).name

    if filename in ("", ".", ".."):
        raise ValueError("Invalid archive filename.")

    archive = CACHE_DIR / data["name"] / data["version"] / filename
    archive.parent.mkdir(parents=True, exist_ok=True)

    if archive.exists():
        print(f"Using cached archive: {filename}")
        verify_archive(archive, data["sha256"])
        return archive

    print(f"Downloading: {data['url']}")

    with tempfile.TemporaryDirectory(dir=archive.parent) as directory:
        temporary = Path(directory) / filename

        with urlopen(data["url"], timeout=60) as response:
            if urlparse(response.geturl()).scheme != "https":
                raise ValueError("Download redirected outside HTTPS.")

            with temporary.open("wb") as file:
                shutil.copyfileobj(response, file)

        verify_archive(temporary, data["sha256"])
        temporary.replace(archive)

    return archive


def extract_archive(archive: Path, destination: Path) -> None:
    """Extract a verified source archive."""
    if destination.exists():
        print(f"Source already extracted: {destination}")
        return

    destination.parent.mkdir(parents=True, exist_ok=True)

    print(f"Extracting: {archive.name}")

    with tempfile.TemporaryDirectory(dir=destination.parent) as directory:
        staging = Path(directory)

        with tarfile.open(archive, "r:*") as source:
            source.extractall(staging, filter="data")

        entries = list(staging.iterdir())

        if (
            len(entries) != 1
            or entries[0].is_symlink()
            or not entries[0].is_dir()
        ):
            raise ValueError(
                "Expected an archive containing one top-level directory."
            )

        entries[0].rename(destination)

    print(f"Source ready: {destination}")


def main() -> int:
    """Run the dependency acquisition command."""
    parser = argparse.ArgumentParser(
        description="Acquire and prepare a JobOS source dependency."
    )
    parser.add_argument("dependency", type=Path)
    args = parser.parse_args()

    try:
        data = load_dependency(args.dependency)
        validate_dependency(data)

        archive = acquire_archive(data)

        destination = SOURCE_DIR / data["name"] / data["version"]

        extract_archive(archive, destination)

    except (OSError, ValueError, tarfile.TarError) as error:
        print(f"Error: {error}", file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())