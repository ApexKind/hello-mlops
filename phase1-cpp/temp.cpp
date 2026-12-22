// temp.cpp — W1 复健周验收题（DAY 1-3 回收：nullptr / 引用 / const / 重载 / 默认参数 / constexpr / struct / 回调 / lambda）
// 编译：g++ -std=c++20 -Wall -Wextra -pedantic -o temp phase1-cpp/temp.cpp && ./temp
// 期望输出：
//   [INFO] day1 default param
//   [WARN] day1 explicit level
//   mean = 21.13
//   70.70 71.78 67.64
// 六个 TODO 全部完成后应为零警告、输出与期望一致。

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// TODO 1：给 log() 补一个 level 参数，类型 const std::string&，默认值 "INFO"，
//         并把函数体里的 level 用起来。让 main 里两种调用都合法。
//         想一想：为什么默认参数只能写在声明处、且必须从右往左连续？
// ---------------------------------------------------------------------------
void log(const std::string& msg /* TODO 1: 补 level 参数 + 默认值 */) {
    std::cout << "[INFO] " << msg << '\n';   // TODO 1: 改成用 level
}

// ---------------------------------------------------------------------------
// TODO 2：把 f_offset() 改成 constexpr，让下面的 static_assert 在编译期通过。
//         想一想：为什么 constexpr 函数在 C++11 要求函数体只有一条 return，C++14 起放开了？
// ---------------------------------------------------------------------------
int f_offset() {
    return 32;
}

// ---------------------------------------------------------------------------
// TemperatureDataset：一组摄氏温度 + 基本统计。
// ---------------------------------------------------------------------------
class TemperatureDataset {
public:
    // TODO 3a：给这个构造函数加 explicit，阻止 `TemperatureDataset d = 3;` 这类隐式转换。
    TemperatureDataset(std::vector<double> celsius)
        : celsius_(std::move(celsius)) {}

    // TODO 3b：mean() 应是 const 成员函数（它不修改数据），并对空数据集抛 std::runtime_error 防除零。
    double mean() {
        double sum = 0.0;
        for (double c : celsius_) sum += c;
        return sum / static_cast<double>(celsius_.size());
    }

    // TODO 3c：返回 {21.5, 22.1, 19.8} 三个样本。
    static TemperatureDataset from_mock() {
        // TODO 3c
    }

    // map_all：对每个元素调用 fn 并返回新数据集（模板版，接受 lambda / 函数指针 / std::function）。
    // TODO 4：把下面 map_all 的 const 修饰补上——它不修改数据，应当允许在 const 对象上调用。
    template <typename F>
    TemperatureDataset map_all(F&& fn) /* TODO 4: 加 const */ {
        std::vector<double> out;
        out.reserve(celsius_.size());
        for (double c : celsius_) out.push_back(fn(c));
        return TemperatureDataset(std::move(out));
    }

    const std::vector<double>& data() const noexcept { return celsius_; }

private:
    std::vector<double> celsius_;
};

// 摄氏 → 华氏：F = C * 9 / 5 + 32
double to_fahrenheit(double c) {
    return c * 9.0 / 5.0 + f_offset();
}

int main() {
    log("day1 default param");            // 依赖 TODO 1
    log("day1 explicit level", "WARN");   // 依赖 TODO 1

    static_assert(f_offset() == 32, "f_offset must be 32");  // 依赖 TODO 2

    auto ds = TemperatureDataset::from_mock();               // 依赖 TODO 3c
    std::cout << "mean = " << ds.mean() << '\n';             // 依赖 TODO 3b，期望 21.13

    // TODO 5：用 lambda + map_all 生成华氏数据集并打印，期望 70.70 71.78 67.64
    //         （各保留 2 位小数、空格分隔、末尾换行；std::fixed + std::setprecision）。
    //         提示：to_fahrenheit 是自由函数，lambda 里调用它不需要捕获任何东西。

    // TODO 6（选做）：遍历华氏数据集，任何 > 70.0 的值用 log(..., "WARN") 打一行告警。

    return 0;
}
