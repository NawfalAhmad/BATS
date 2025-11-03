from django.db import models

class Device(models.Model):
    device_id = models.CharField(max_length=128,unique=True)
    label = models.CharField(max_length=256,blank=True,null=True)
    created_at = models.DateTimeField(auto_now_add=True)
    def __str__(self):
        return self.device_id

class Telemetry(models.Model):
    device = models.ForeignKey(Device,on_delete=models.CASCADE,null=True)
    lat = models.FloatField(null=True,blank=True)
    lon = models.FloatField(null=True,blank=True)
    barcode = models.CharField(max_length=256,null=True,blank=True)
    raw = models.JSONField(null=True,blank=True)
    timestamp = models.DateTimeField(auto_now_add=True)
    def __str__(self):
        return f"{self.device_id if hasattr(self,'device_id') else self.pk} {self.timestamp}"
