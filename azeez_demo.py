import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
from ultralytics import YOLO
import cv2

class AzeezMasterclassDemo(Node):
    def __init__(self):
        super().__init__('azeez_demo')
        # Subscribes to the default TurtleBot 4 camera topic stream
        self.subscription = self.create_subscription(
            Image, '/intel_realsense_r200/camera_1/image_raw', self.image_callback, 10)
        self.bridge = CvBridge()
        self.model = YOLO('yolov8n.pt')
        self.get_logger().info('=============================================')
        self.get_logger().info('Azeez@MSI-Vector: VISION TRACKING NODE ONLINE!')
        self.get_logger().info('=============================================')

    def image_callback(self, msg):
        try:
            cv_frame = self.bridge.imgmsg_to_cv2(msg, desired_encoding='bgr8')
            results = self.model(cv_frame, verbose=False)
            annotated_frame = results.plot()
            cv2.imshow("MSI Vector 18 HX AI - ROS2 Perception Stream", annotated_frame)
            cv2.waitKey(1)
        except Exception as e:
            self.get_logger().error(f'Stream Processing Error: {str(e)}')

def main(args=None):
    rclpy.init(args=args)
    node = AzeezMasterclassDemo()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
