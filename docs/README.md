# Operation and verification

## Build
从仓库根目录出发，依次执行：
cmake -S . -B build
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure

运行核心演示程序：
./build/core_demo

结构校验：
python3 tools/validate_structure.py

## Debug output
执行 Q4 调试程序命令：
./build/debug_task
修复前初始错误输出：S1 no -1 yes 0
修复后目标输出：S1 no 5 yes 0

## ROS 2 demo
在 Ubuntu 24.04 + ROS 2 环境下：
source /opt/ros/jazzy/setup.bash
cd ros2_ws
colcon build --symlink-install
source install/setup.bash
ros2 launch warehouse_dispatch warehouse_demo.launch.py

预期输出六条：
ACCEPT 01 S1
ACCEPT 02 S2
REJECT 03
COMPLETE 01
REJECT 04
WAITED 1

## Failure notes
故障 1：bash: /opt/ros/jazzy/setup.bash: No such file or directory
  排查定位：系统未安装 Jazzy 或版本路径不同
  可执行命令：运行 ls /opt/ros/ 查看实际版本，修改 source 的路径
故障 2：执行 launch 后终端卡住，节点未自动退出
  排查定位：simulator 未发布 WAIT 或 dispatcher 未调用 rclcpp::shutdown()
  可执行命令：检查两个节点的 handle_event 或定时器逻辑中是否包含关闭指令

## AI usage declaration
是否使用 AI：是
工具：Copilot (VS Code)
帮助范围：Q1 核心库架构、Q4 事务修复、Q2 ROS 2 节点编写、Q5 文档整理
验证方式：运行 ctest，Q4 运行 ./build/debug_task 验证，Q2 在 ROS 2 跑通 launch 并捕获输出
归档位置：C:\Users\qyt07\AppData\Roaming\Code\User\workspaceStorage
