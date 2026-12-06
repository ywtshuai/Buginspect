# LLM4SA 移植说明（新数据集 + DeepSeek + WSL2）

本仓库在原 LLM4SA 源码基础上做了如下移植，所有改动都在 `llm4sa/` 内：

## 1. 改动清单

| 文件 | 改动 |
| --- | --- |
| `conf/config.json` | 改为 DeepSeek 配置（api key / base_url / model） |
| `conf/jsoninfo.py` | 把配置写入 `DEEPSEEK_*` 环境变量 |
| `src/utils/gptcore.py` | 去掉 `openai`/`tiktoken`，改用标准库 `urllib` 直连 DeepSeek；因 DeepSeek 不支持 `n` 参数，改为发起 `n_choices` 次独立请求 |
| `src/bug-inspector/inspector.py` | 模型白名单改为 `deepseek-flash`；bug_type 分发新增 `df`(双重释放)/`rl`(资源泄漏)；修正原代码遗漏的 `ml` 类型 |
| `src/bug-inspector/main.py` | 同步模型白名单与 bug_type 列表 |
| `src/bug-inspector/prompt_df.py` | 新增：双重释放 few-shot prompt |
| `src/bug-inspector/prompt_rl.py` | 新增：资源泄漏 few-shot prompt |
| `src/dataset_adapter/md_to_json.py` | 新增：解析 `.md` 告警表 → LLM4SA bug-report JSON；含路径解析（大小写、项目名前缀、基名歧义）与规则id→bug_type 映射 |
| `run_all.py` | 新增：批量驱动（遍历 16 项目 487 条告警，调用原提取器 + 检查器，产出独立结果文件，支持断点续跑） |

**未改动**：`src/code-extractor/extract_code_snippet.py`（保持原 Linux 版本，依赖 cscope/ctags/cqmakedb）。

## 2. 规则 id → bug_type 映射

| 规则 id | bug_type | 说明 |
| --- | --- | --- |
| NPD / NPD_COMMON_S / NPD_CMP_S / NPD_NFR_S | `npd` | 空指针解引用 |
| MEMORY_LEAK_S | `ml` | 内存泄漏 |
| UNINIT_VAR_S | `uva` | 未初始化变量 |
| USE_AFTER_FREE_S | `uaf` | 释放后使用 |
| OOB_READ_S / OOB_WRITE_S | `bof` | 越界读写（缓冲区溢出） |
| DOUBLE_FREE_S | `df` | 双重释放（新增 prompt） |
| RESOURCE_LEAK_S | `rl` | 资源泄漏（新增 prompt） |

## 3. 前置条件（WSL2 / Linux）

```sh
# 进入 WSL2 (Ubuntu)，数据集在 D 盘会被挂载到 /mnt/d
cd /mnt/d/JoernVuln/JoernVuln

# 依赖
sudo apt -y install cscope codequery libjansson-dev wget autoconf automake pkg-config cmake unzip tzdata libncurses5
# 无需再安装 openai/tiktoken（客户端已改用标准库）

# 安装 universal-ctags（原仓库脚本，带 JSON 输出与函数 end 信息）
./llm4sa/scripts/install/install_ctags-6.0.0.sh
```

> 说明：代码提取器需要 `cscope`、`ctags`(universal-ctags)、`cqmakedb`(codequery)。若 `codequery` 不在 apt 源里，请按原仓库 `README.md` 2.1/2.2 节安装。

## 4. 配置 API key

编辑 `conf/config.json`，填入真实 key：

```json
{
  "deepseek_api_key": "sk-你的真实key",
  "base_url": "https://api.deepseek.com",
  "model": "deepseek-flash",
  ...
}
```

## 5. 运行

### 5.1 先做解析校验（不调 LLM，也不跑提取器）

```sh
cd llm4sa
python3 run_all.py --dataset ../docs/benchmarks/macro --parse-only
```

预期输出 16 个项目 `unresolved=0`。

### 5.2 全量运行（生成结果）

```sh
cd llm4sa
python3 run_all.py --dataset ../docs/benchmarks/macro --out results
```

- 每条告警：提取器按告警位置提取函数片段，检查器用 DeepSeek 查询 `n_choices=7` 次，多数投票得到 `real bug / false alarm / unknown`，再跨片段聚合。
- 结果写入 `results/`（独立结果文件，不改动原 `.md`）：
  - `results/state.jsonl`：逐条 JSON（含结论 + LLM 原文 + 各片段结论），断点续跑依据。
  - `results/all_results.csv`：汇总表（项目/序号/规则id/规则描述/文件/行号/结论/理由）。
  - `results/<项目>/results.csv`：分项目表。
  - `results/<项目>/details/<序号>/`：该告警的 7 次 LLM 原始回答。

常用参数：`--projects a,b`（只跑指定项目）、`--limit N`（只跑前 N 条调试）、`--max-level 1`（覆盖调用方提取深度；默认 npd/uva 为 1，其余为 0）。

断点续跑：直接重跑同一 `--out`，已完成的告警（在 `state.jsonl` 中）会被跳过。

## 6. 已知事项

1. **`prompt_dyz.py` 为空**：`dyz` 是除零（`dbz`）类型，原代码只登记未实现，且新数据集无除零告警，故不影响；保持原样。
2. **路径歧义**：个别告警的"所在文件"只有基名（如 `main.cpp`、`Music.cpp`），适配器会用行号 + 行内容做消歧；全部 487 条均可唯一解析（`--parse-only` 已验证 `unresolved=0`）。
3. **提取器副作用**：`extract_code_snippet.py`（原代码）会在每个项目源码目录内生成 `cscope.files`/`cscope.out`/`tags`/`project.db` 缓存文件；如需保持数据集目录干净，可先复制一份源码再跑。
4. **查询规模**：487 条 × 7 次 = 3409 次 LLM 调用，请留意 token/时间成本。
