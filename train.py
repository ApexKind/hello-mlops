"""最小可复现的 PyTorch 训练示例。

用合成的二维数据训练一个二层 MLP，把平面上的点按象限分成 4 类。
不需要下载任何数据集，纯 CPU 几秒跑完。

用途：验证 Python 环境 / PyTorch / Git 这条链路是否打通。
"""

import torch
import torch.nn as nn
import torch.optim as optim


def make_data(n_per_class: int = 300, seed: int = 42):
    """生成四个簇的二维点，标签按象限编号 0~3。"""
    g = torch.Generator().manual_seed(seed)
    centers = torch.tensor(
        [
            [2.0, 2.0],    # 第一象限
            [-2.0, 2.0],   # 第二象限
            [-2.0, -2.0],  # 第三象限
            [2.0, -2.0],   # 第四象限
        ]
    )
    xs, ys = [], []
    for label, center in enumerate(centers):
        noise = torch.randn(n_per_class, 2, generator=g) * 0.7
        xs.append(center + noise)
        ys.append(torch.full((n_per_class,), label, dtype=torch.long))
    return torch.cat(xs), torch.cat(ys)


class MLP(nn.Module):
    """两层隐藏层的全连接网络。"""

    def __init__(self, in_dim: int = 2, hidden: int = 32, n_class: int = 4):
        super().__init__()
        self.net = nn.Sequential(
            nn.Linear(in_dim, hidden),
            nn.ReLU(),
            nn.Linear(hidden, hidden),
            nn.ReLU(),
            nn.Linear(hidden, n_class),
        )

    def forward(self, x):
        return self.net(x)


def train(model, x, y, epochs: int = 200, lr: float = 0.05):
    optimizer = optim.Adam(model.parameters(), lr=lr)
    loss_fn = nn.CrossEntropyLoss()

    for epoch in range(1, epochs + 1):
        optimizer.zero_grad()
        logits = model(x)
        loss = loss_fn(logits, y)
        loss.backward()
        optimizer.step()

        if epoch == 1 or epoch % 40 == 0:
            acc = (logits.argmax(dim=1) == y).float().mean().item()
            print(f"epoch {epoch:3d} | loss {loss.item():.4f} | acc {acc:.4f}")

    return model


def main():
    torch.manual_seed(0)

    x, y = make_data()

    # 打乱后按 8:2 划分训练集与测试集
    perm = torch.randperm(x.size(0))
    x, y = x[perm], y[perm]
    split = int(len(x) * 0.8)
    x_train, y_train = x[:split], y[:split]
    x_test, y_test = x[split:], y[split:]

    print(f"训练样本 {len(x_train)} / 测试样本 {len(x_test)}")
    print(f"torch 版本 {torch.__version__} | CUDA 可用 {torch.cuda.is_available()}")
    print("-" * 46)

    model = MLP()
    train(model, x_train, y_train)

    with torch.no_grad():
        test_acc = (model(x_test).argmax(dim=1) == y_test).float().mean().item()

    print("-" * 46)
    print(f"测试集准确率 {test_acc:.4f}")


if __name__ == "__main__":
    main()
