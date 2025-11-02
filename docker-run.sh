docker run -d \
  --name sokol \
  -p 4001:4001 \
  -v $(pwd)/config:/app/config \
  -v $(pwd)/uploads:/app/uploads \
  --restart always \
  sokol
