# AGENTS.md — kungfu_cms

> AI agent 进入本仓库的第一入口。人类读者请从 README.md 开始。

## 必读顺序

1. 本文件
2. README.md（分支定位与最小使用面）
3. `docs/cms-runtime.md`（运行时共享读变量等分支行为）

## 项目一句话

上游功夫 Kungfu 的 cms_kungfu 分支：只为 cms_market_gateway 提供
journal/paged 最小运行库；不构建 wingchun / Python 绑定。

## 红线（违反任何一条都必须有用户明确拍板）

1. **不打乱上游结构**：不重排目录、不改构建系统骨架；新增行为一律以
   opt-in（环境变量/编译选项）实现，默认行为与上游一致。
2. **改动必须独立成 commit** 并在 README「本分支保留了什么」清单里登记；
   commit message 用英文。
3. **私有交易 journal 禁止开启** `KUNGFU_JOURNAL_SHARED_READ`（0644 共享读
   只对公开行情数据）。
4. 本目录不单独构建/发布；构建与验收以 `../cms_market_gateway` 为准。
5. 不从上游批量 merge；需要的上游修复逐条 cherry-pick 并记录理由。

## 常用命令

```bash
git log --oneline cms_kungfu        # 分支修复链
# 构建走网关：../cms_market_gateway/tools/build.py --kungfu-source ../kungfu_cms ...
```
