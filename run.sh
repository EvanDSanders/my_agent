set -e

pebble clean

# pebble wipe
# pebble kill

# killall -9 qemu-system-arm 2>/dev/null || true
# killall -9 pypkjs 2>/dev/null || true


# convert frames to apng
# start_frame=1

# ffmpeg -y -framerate 15 -start_number $start_frame -i ./renders/core/%04d.png -vf "scale=trunc(iw/2)*2:trunc(ih/2)*2" -c:v libx264 -r 30 -pix_fmt yuv420p ./renders/core/output.mp4
# ffmpeg -y -i ./renders/core/output.mp4 ./renders/core/output.apng
# set +e
# rm ./resources/core.png
# set -e
# mv ./renders/core/output.apng ./resources/core.png


pebble build




# DISPLAY=:0 pebble install --logs --emulator flint

pebble install --logs --phone 100.71.141.61