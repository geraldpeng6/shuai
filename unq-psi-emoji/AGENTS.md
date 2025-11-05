# AGENTS 统一规范与项目结构

本文件定义本仓库的统一工程规范、模块边界与协作流程，以支持长期可维护性与模块解耦。

## 1. 项目结构

```
unq-psi-emoji/
├─ CMakeLists.txt
├─ README.md
├─ AGENTS.md                 # 本文件：规范与结构
├─ doc/
│  ├─ design.md              # 设计文档（中文）
│  └─ paper.md               # 论文精简版（中文）
├─ src/
│  ├─ common/                # 通用、无状态、可复用组件（header-only/轻实现）
│  │  ├─ emoji_hash.hpp      # Emoji/字符串 → 64-bit 哈希
│  │  ├─ cuckoo.hpp          # 布谷鸟哈希（header-only 集合）
│  │  └─ network.hpp         # 阻塞式 TCP 客户端（SendRecv）
│  ├─ client/
│  │  ├─ main.cpp            # 客户端入口（解析参数、调度引擎）
│  │  └─ client_engine.cpp   # 查询与阈值判定（模块编排）
│  ├─ server/
│  │  ├─ main.cpp            # 服务器入口（配置、启动监听）
│  │  ├─ server_engine.cpp   # 监听/解析/查询/响应
│  │  └─ he_dummy.hpp        # 同态加法“占位实现”（可替换为 SEAL/BFV）
│  └─ mpc/
│     ├─ shamir.hpp          # (t,n) 门限秘密分享
│     └─ cmp.hpp             # 私有阈值比较（教学版）
└─ test/
   └─ demo_data.hpp          # Emoji 示例数据
```

- 模块依赖方向：`client|server → common, mpc`；`common` 与 `mpc` 均不依赖上层。
- 任何跨模块依赖需通过头文件接口，严禁反向依赖与“便利包含”。

## 2. 代码风格

- C++ 标准：C++17。禁止使用非必要的编译器扩展。
- 命名：
  - 类型/类：`CamelCase`（如 `ServerEngine`）
  - 函数/变量：`lower_snake_case`（如 `build_map`）
  - 常量：`kUpperCamel`（如 `kMaxKicks`）或 `ALL_CAPS` 宏
- 文件：
  - 头文件仅暴露最小必要接口；实现细节隐藏在 `*.cpp`。
  - header-only 组件需标注用途与复杂度，避免臃肿。
- 注释：
  - 中文为主，必要时补充英文术语。
  - 接口、数据结构、协议格式必须在声明处注释清晰。
- 错误处理：
  - 底层函数抛出 `std::runtime_error`/`invalid_argument`，调用方负责捕获与兜底输出。
  - 不在库层打印日志，打印仅在可执行程序入口或 Engine 层。

## 3. 网络协议（教学版）

- 请求：ASCII 十进制 `uint64` 哈希值+可选换行，例如：`18446744073709551615\n`
- 响应：`"1"` 或 `"0"`（表示命中或未命中）。
- 服务器为简单阻塞式每连接一次请求。生产可替换为 epoll/asio/TLS。

## 4. 可替换策略

- 真同态加密：用 SEAL/BFV 替换 `server/he_dummy.hpp`，保持 `Enc/Dec/Add` 接口。
- 网络层：将 `common/network.hpp` 替换为 TLS/Asio 实现，保持 `SendRecv` 签名不变。
- 哈希：仅修改 `EmojiHash`，返回 `uint64_t` 不变，其他模块无需改。
- 秘密分享/比较：保持 `Share` 与函数签名，内部实现可升级为高阶 MPC。

## 5. 依赖与构建

- 纯标准库，无第三方依赖。可直接 `cmake -B build && cmake --build build`。
- 可执行文件输出目录：`build/client` 与 `build/server`。

## 6. 质量门禁

- PR 必须包含：
  - 功能说明 + 行为变化
  - 单元或集成测试步骤（命令行）
  - 影响的模块与接口清单
- 任何跨模块改动需更新 `AGENTS.md` 对应规范段落。

## 7. 运行手册（最小示例）

- 启动 3 台服务器：
  - `./build/server/server 0 127.0.0.1 9000`
  - `./build/server/server 1 127.0.0.1 9001`
  - `./build/server/server 2 127.0.0.1 9002`
- 客户端查询（阈值 k=2）：
  - `./build/client/client 127.0.0.1:9000,127.0.0.1:9001,127.0.0.1:9002 2 😀 😎 🔑 😎 🎉`

以上规范即为“单一事实来源”，新增/重构请先更新本文件后实施。
