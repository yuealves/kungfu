# kungfu_cms（yuealves/kungfu 的 cms_kungfu 分支）

> 这是功夫 Kungfu（Taurus.ai）的**定制分支**，为
> [`cms_market_gateway`](../cms_market_gateway/README.md)（招商逐笔行情网关）提供
> journal/paged 运行库。上游的完整介绍/教程/安装文档不再本分支重复维护；
> 本文件只描述**本分支与上游的差异和我们用到的最小面**。

## 本分支保留了什么

- journal 修复链（截至 `a99ac61b`）：纳秒时钟、merge winner 重检、
  下一页未就绪不回退到第一页；以及最小 Ubuntu/native 构建选项。
- `a776600cb`：`KUNGFU_JOURNAL_SHARED_READ=1` 时，journal 页与预分配 TEMP_PAGE
  以 **0644** 创建（需配合 umask 0022）；不设该变量仍为 0600。IPC/通信文件恒 0600。
  用途：共享宿主机上公开行情数据的只读共享；**私有交易 journal 严禁开启**。

## 我们怎么用它（最小面）

- 只构建 **journal / paged** 库：关闭 `BUILD_PYTHON_BINDINGS`、`INSTALL_PYTHON_RUNTIME`、
  `BUILD_WINGCHUN`。不构建、不使用 wingchun 与 Python 绑定。
- 消费方（构建/打包/部署/验收）在 `cms_market_gateway`；其自带最小 `cms_paged`
  启动器（构造 PageEngine 前预置 lazy timer、在构造外接管退出信号、不启动交易控制器）。
- 本分支源码对网关构建**只读**；需要的变更走新 commit，不就地改构建产物。

## 构建（由网关驱动，不要在本目录单独构建发布）

```bash
cd ../cms_market_gateway
python3 tools/build.py --kungfu-source ../kungfu_cms \
  --boost-root ~/.local/opt/kungfu/toolchain/boost-1.62.0 --jobs 2
```

## 上游简介（精简备查）

功夫是 Taurus.ai 的低延迟交易执行系统：易筋经(yijinjing)=纳秒级时间序列内存数据库；
咏春(wingchun)=策略执行引擎；长拳(longfist)=柜台数据标准化；开源版仅含 CTP/XTP 对接。
上游要求 CentOS 7+ 或 Docker（`taurusai/kungfu-devel`）——**本分支都不需要**：
Ubuntu 22.04+ 原生构建最小库即可。运行时的分支特定说明见 [docs/cms-runtime.md](docs/cms-runtime.md)。

License: Apache License 2.0（保留上游版权与许可）。
