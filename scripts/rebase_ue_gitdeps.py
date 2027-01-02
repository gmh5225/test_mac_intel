#!/usr/bin/env python3
"""Rebuild an old UE dependency manifest around currently live Epic CDN blobs.

Epic retired the pre-migration pack URLs used by UE4-era Commit.gitdeps.xml
files. Many of the same content-addressed blobs are still present in newer
UE5 manifests. This script rewrites the old manifest in-place so it fetches
only exact hash matches from a newer manifest. Missing old files are omitted;
the compile then proves whether any are actually required.
"""

import argparse
import sys
import urllib.request
import xml.etree.ElementTree as ET

KNOWN_DEAD_PACKS = {"60079f44b8b7b6c3f432fb78bff5b16074a33000"}

# Build-tool-only compatibility substitutions. cl-filter.exe does not compile or
# link engine objects; it only launches MSVC and filters diagnostics. UE4.26/5.0
# expect a retired build of this wrapper, while UE5.1+ use the currently live one.
BUILD_TOOL_SUBSTITUTIONS = {
    "Engine/Build/Windows/cl-filter/cl-filter.exe",
    "Engine/Binaries/DotNET/Ionic.Zip.Reduced.dll",
    "Engine/Binaries/DotNET/RPCUtility.exe",
}


def load_xml(source):
    if source.startswith(("http://", "https://")):
        with urllib.request.urlopen(source, timeout=120) as response:
            return ET.fromstring(response.read())
    return ET.parse(source).getroot()


def array_element(root, name):
    element = root.find(name)
    if element is None:
        raise ValueError(f"manifest lacks <{name}>")
    return element


def replace_children(parent, tag, rows):
    for child in list(parent):
        parent.remove(child)
    for row in rows:
        ET.SubElement(parent, tag, row)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("old_manifest")
    parser.add_argument("reference_manifest")
    args = parser.parse_args()

    old = ET.parse(args.old_manifest)
    old_root = old.getroot()
    reference_root = load_xml(args.reference_manifest)

    old_files = [dict(row.attrib) for row in array_element(old_root, "Files")]
    reference_blobs = {}
    reference_packs = {}
    reference_files = {}
    for row in array_element(reference_root, "Blobs"):
        if row.attrib.get("PackHash") not in KNOWN_DEAD_PACKS:
            reference_blobs[row.attrib["Hash"]] = dict(row.attrib)
    for row in array_element(reference_root, "Packs"):
        if row.attrib.get("Hash") not in KNOWN_DEAD_PACKS:
            reference_packs[row.attrib["Hash"]] = dict(row.attrib)
    for row in array_element(reference_root, "Files"):
        if row.attrib.get("Hash") in reference_blobs:
            reference_files[row.attrib["Name"]] = dict(row.attrib)

    retained_files = []
    missing_files = []
    substituted_files = []
    for row in old_files:
        if row.get("Hash") in reference_blobs:
            retained_files.append(row)
            continue
        reference = reference_files.get(row.get("Name", ""))
        if row.get("Name") in BUILD_TOOL_SUBSTITUTIONS and reference:
            substituted = dict(row)
            substituted["Hash"] = reference["Hash"]
            retained_files.append(substituted)
            substituted_files.append(row["Name"])
            continue
        missing_files.append(row)

    retained_hashes = {row["Hash"] for row in retained_files}
    blobs = []
    used_packs = set()
    for blob_hash in sorted(retained_hashes):
        live = reference_blobs[blob_hash]
        pack_hash = live["PackHash"]
        if pack_hash not in reference_packs:
            raise ValueError(f"reference blob {blob_hash} uses missing pack {pack_hash}")
        blobs.append(
            {
                "Hash": blob_hash,
                "Size": live.get("Size", "0"),
                "PackHash": pack_hash,
                "PackOffset": live.get("PackOffset", "0"),
            }
        )
        used_packs.add(pack_hash)

    packs = [reference_packs[pack_hash] for pack_hash in sorted(used_packs)]
    compressed = sum(int(row.get("CompressedSize", "0")) for row in packs)
    uncompressed = sum(int(row.get("Size", "0")) for row in packs)

    replace_children(array_element(old_root, "Files"), "File", retained_files)
    replace_children(array_element(old_root, "Blobs"), "Blob", blobs)
    replace_children(array_element(old_root, "Packs"), "Pack", packs)
    old_root.set("BaseUrl", reference_root.attrib.get("BaseUrl", "https://cdn.unrealengine.com/dependencies").replace("http://", "https://"))
    old.write(args.old_manifest, encoding="utf-8", xml_declaration=True)

    print(f"retained exact-hash files: {len(retained_files)}")
    print(f"omitted unavailable files: {len(missing_files)}")
    print(f"substituted build-tool files: {len(substituted_files)}")
    for name in substituted_files:
        print(f"substituted build-tool file: {name}")
    print(f"referenced live packs: {len(packs)}")
    print(f"pack upper-bound compressed bytes: {compressed}")
    print(f"pack upper-bound uncompressed bytes: {uncompressed}")
    if not retained_files:
        raise ValueError("no reusable exact-hash dependency blobs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
