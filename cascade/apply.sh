set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
if [ ! -f src/newb/config.h ]; then
  echo "run this from the repo root"
  exit 1
fi
cp "$here/src/newb/config.h" src/newb/config.h
cp "$here/src/newb/pack_config.toml" src/newb/pack_config.toml
cp "$here/.github/workflows/cascade-mcpack.yml" .github/workflows/cascade-mcpack.yml
cp "$here/license.newb-x-mcbe" license.newb-x-mcbe
mkdir -p tools
cp "$here/tools/palette.py" "$here/tools/color_to_config.py" tools/
if [ -f assets/subpacks/box_clouds/textures/environment/clouds.png ]; then
  cp assets/subpacks/box_clouds/textures/environment/clouds.png assets/textures/environment/clouds.png
  rm -rf assets/subpacks/box_clouds
fi
echo "done. next: python3 -m pip install -r requirements.txt && ./build.sh setup && ./build.sh pack -p android"
