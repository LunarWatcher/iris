#!/usr/bin/bash

git_root=$(git rev-parse --show-toplevel)
cd "${git_root}"

version=${1}

if [[ "$version" == "" || ! "$version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then

    echo "Invalid version: $version"
    echo "Must be in the format x.y.z (i.e. 0.5.0)"
    exit 1
fi

mv docs/changelogs/unreleased.md docs/changelogs/v$version.md

cat <<EOF > docs/changelogs/unreleased.md
---
{
    "type": "changelog",
    "hidden": true
}
---
## Language changes

## API changes

{% include "partials/api-changes.iris" %}
EOF
