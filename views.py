from rest_framework.decorators import api_view
from rest_framework.response import Response
from .serializers import TelemetrySerializer,DeviceSerializer
from .models import Telemetry,Device
from .firebase_client import FirebaseClient
from django.conf import settings

firebase = FirebaseClient(settings.FIREBASE_CONFIG_PATH)

@api_view(["POST"])
def telemetry(request):
    data = request.data.copy()
    if "device_id" not in data:
        return Response({"error":"no_device_id"},status=400)
    serializer = TelemetrySerializer(data=data)
    if serializer.is_valid():
        t = serializer.save()
        push = {"device_id":data.get("device_id"),"lat":data.get("lat"),"lon":data.get("lon"),"timestamp":str(t.timestamp)}
        firebase.push_telemetry(push)
        return Response({"status":"ok"})
    return Response(serializer.errors,status=400)

@api_view(["POST"])
def attendance(request):
    data = request.data.copy()
    if "device_id" not in data:
        return Response({"error":"no_device_id"},status=400)
    serializer = TelemetrySerializer(data=data)
    if serializer.is_valid():
        t = serializer.save()
        push = {"device_id":data.get("device_id"),"barcode":data.get("barcode"),"timestamp":str(t.timestamp)}
        firebase.push_attendance(push)
        return Response({"status":"ok"})
    return Response(serializer.errors,status=400)

@api_view(["GET"])
def recent_telemetry(request):
    q = Telemetry.objects.order_by("-timestamp")[:100]
    out = []
    for t in q:
        out.append({"device_id":t.device.device_id if t.device else None,"lat":t.lat,"lon":t.lon,"barcode":t.barcode,"timestamp":str(t.timestamp)})
    return Response(out)
