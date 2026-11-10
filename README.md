# hello-mlops

一个最小可复现的 PyTorch 训练示例，用来验证本地开发环境（Python / PyTorch / Git / GitHub）是否完整打通。

## 这个项目做什么

用合成数据训练一个两层 MLP，把平面上的点按象限分成 4 类。不下载任何数据集，纯 CPU 几秒跑完。

## 环境

| 项 | 值 |
|---|---|
| Python | 3.12.16（conda 环境 `ml`，位于 `E:\conda\envs\ml`） |
| PyTorch | 2.15.0+cpu |
| 硬件 | i7-13620H / 16GB / 无独立显卡，因此只用 CPU 版 |
| 系统 | Windows 11 25H2 (build 26200) |

## 运行

```powershell
conda activate ml
python train.py
```

预期输出（末尾两行）：

```
测试集准确率 1.0000
```

## 目录说明

```
hello-mlops/
├── train.py        # 训练脚本：造数据 → 建模型 → 训练 → 评估
├── .gitignore      # 排除缓存、模型权重、虚拟环境
└── README.md
```

## 为什么用合成数据

`torchvision.datasets.MNIST` 需要联网下载，网络不稳时会卡住并留下半截缓存目录。这个项目的目的只是验证「PyTorch 能算 + 代码能跑 + Git 能推」，所以用 `torch.randn` 现场造数据，零下载依赖。

## 下一步可以做的事

- 换成真实数据集（sklearn 的 `make_classification` 或 MNIST）
- 把模型保存成 `.pth` 并写一个 `predict.py` 加载推理
- 加一个 GitHub Actions 工作流，每次 push 自动跑一次 `python train.py`
