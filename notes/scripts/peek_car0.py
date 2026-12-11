import rclpy, time, math
from rclpy.qos import qos_profile_sensor_data
from mbmadmsgs.msg import CarOutputsExtList, CarOutputsList
rclpy.init(); n=rclpy.create_node('peek_car0'); last={'e':0,'v':0}
def ce(m):
    t=time.time()
    if t-last['e']<0.5: return
    last['e']=t
    for c in m.list:
        if c.carid==0: print('LOCATE', {k:getattr(c,k) for k in c.get_fields_and_field_types() if k not in('cpseq',)}, flush=True)
def cv(m):
    t=time.time()
    if t-last['v']<0.5: return
    last['v']=t
    for c in m.list:
        print('VISION', {k:getattr(c,k) for k in c.get_fields_and_field_types() if k not in('cpseq',)}, flush=True)
n.create_subscription(CarOutputsExtList,'/mad/locate/caroutputsext',ce,qos_profile_sensor_data)
n.create_subscription(CarOutputsList,'/mad/vision/caroutputs',cv,qos_profile_sensor_data)
end=time.time()+4
while time.time()<end: rclpy.spin_once(n,timeout_sec=0.05)
