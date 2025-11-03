import json
from pyrebase import initialize_app

class FirebaseClient:
    def __init__(self,config_path):
        try:
            with open(config_path,"r") as f:
                cfg = json.load(f)
            self.app = initialize_app(cfg)
            self.db = self.app.database()
        except Exception:
            self.app = None
            self.db = None

    def push_telemetry(self,data):
        if self.db:
            self.db.child("telemetry").push(data)

    def push_attendance(self,data):
        if self.db:
            self.db.child("attendance").push(data)
