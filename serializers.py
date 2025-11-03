from rest_framework import serializers
from .models import Telemetry,Device

class DeviceSerializer(serializers.ModelSerializer):
    class Meta:
        model = Device
        fields = "__all__"

class TelemetrySerializer(serializers.ModelSerializer):
    device_id = serializers.CharField(write_only=True)
    class Meta:
        model = Telemetry
        fields = ["device_id","lat","lon","barcode","raw","timestamp"]
    def create(self,validated_data):
        device_id = validated_data.pop("device_id",None)
        device,created = Device.objects.get_or_create(device_id=device_id)
        t = Telemetry.objects.create(device=device,**validated_data)
        return t
