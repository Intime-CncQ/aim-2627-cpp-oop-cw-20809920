# Design and debugging record

## Class responsibilities

warehouse：管理订单、拣货站、库存和机器人状态。不依赖调度层或 ROS
dispatch：策略接口（Priority/Stock）与调度器（Scheduler）。不暴露内部站点
audit：按序记录成功事件，失败不写
app：输入规范化（normalize_sku、ID 校验）

## Strategy choice

priority：直接选候选列表首位
stock：选库存最多者；库存相同选 ID 字典序较小者
示例：假设初始 S1(3,idle), S2(3,idle)，订单需 2。priority 选 S1；如果 S1(2,idle), S2(3,idle)，stock 策略选 S2。

## Namespace boundaries

单向依赖：app -> dispatch -> warehouse / audit
领域层 warehouse 独立于调度层与中间件，不得 include dispatch 或 ROS 头文件
保护头文件卫生：包含完整的 include guard，禁止 using namespace

## State transitions

操作情形 | 库存变化 | 机器人状态 | 当前订单ID | Trace变化
派单成功 | 扣减(≥0) | idle→busy | 记录订单 | 追加DISPATCH
派单失败 | 不变 | 不变 | 不变 | 不追加
完成成功 | 不恢复 | busy→idle | 清空 | 追加COMPLETE
重复完成 | 不变 | 不变 | 不变 | 不追加
错误完成 | 不变 | 不变 | 不变 | 不追加

## Debugging evidence

### 修复前输出与修复说明

复现输入：S1=3, S2=5。提交 01(数量2) -> S1 接受；提交 02(数量6) -> S2 拒绝；完成 01；提交 03(数量1) -> S1 接受
错误输出：S1 no -1 yes 0
根因分析：旧代码在 submit 中先执行 item.second -= quantity，然后才判断 item.second < 0，导致拒绝时库存被错误扣成负数
修复说明：先检查站点空闲及库存是否充足，仅在全部条件满足后才执行扣减。修复后输出 S1 no 5 yes 0

### 边界验证

1. 库存不足：库存 2，订单需求 3，派单拒绝，库存保持 2。实际结果：REJECT，库存不变
2. 库存恰好等于数量：库存 1，订单需求 1，派单接受，库存变为 0。实际结果：ACCEPT，库存归零
3. 忙碌站点被跳过：S1 busy，S2 idle 且库存充足，订单派给 S2。实际结果：ACCEPT，S1 不变，S2 变为 busy
