# unq-psi-emoji

教学用 C++17 非平衡 Quorum-PSI 框架（Emoji 示例数据）。

- 一键构建：
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```
- 运行：
```
# 终端 1：启动 3 个服务器
./build/server/server 0 127.0.0.1 9000
./build/server/server 1 127.0.0.1 9001
./build/server/server 2 127.0.0.1 9002

# 终端 2：客户端查询（阈值 k=2）
./build/client/client 127.0.0.1:9000,127.0.0.1:9001,127.0.0.1:9002 2 \
                      😀 😎 🔑 😎 🎉
```

- 设计文档见 `doc/design.md`
- 论文精简版见 `doc/paper.md`
- 统一规范与项目结构见 `AGENTS.md`（必须先读以了解接口边界与替换策略）
