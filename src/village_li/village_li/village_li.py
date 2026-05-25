import rclpy
from rclpy.node import Node
from village_interfaces.msg import Novel
from village_interfaces.srv import Reception

class VillageLi(Node):
    def __init__(self):
        super().__init__('village_li')
        self.get_logger().info('Hello ROS2')
        self.novel_subscriber_ = self.create_subscription(Novel, 'novel_topic', self.subscribe_novel, 10)
        self.money = 20000
        self.reception_service_server = self.create_service(Reception, 'reception_service', self.reception_callback)

    def subscribe_novel(self, msg):
        self.get_logger().info(f'Received novel: {msg.content.data}')
        self.get_logger().info(
            f'Received image: {msg.image.height}x{msg.image.width}, encoding={msg.image.encoding}')

    def reception_callback(self, request, response):
        self.get_logger().info(f'Received reception request: {request.name}, {request.money_request}')
        if request.name == 'wang2':
            if request.money_request > self.money:
                response.result = False
                response.money_give = 0
                self.get_logger().info('Not enough money')
            else:
                response.result = True
                response.money_give = request.money_request
                self.money -= request.money_request
                self.get_logger().info(f'Money given: {request.money_request}')
        else:
            response.result = False
            response.money_give = 0
        return response


def main(args=None):
    rclpy.init(args=args)
    node = VillageLi()
    rclpy.spin(node)
    rclpy.shutdown()
