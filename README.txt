BATS Package
Files:
- images: block_schematic.png, pcb_topview.png
- esp32/esp_main.ino
- backend Django minimal project (bats_backend, bats_app)
- requirements.txt
Instructions:
1. Edit esp_main.ino: set ssid/password and serverUrl and device_id. Upload to ESP32.
2. Install Python requirements, run Django server: python manage.py migrate; python manage.py runserver 0.0.0.0:8000
3. For production, use proper APN, secure keys, SSL, and production DB.