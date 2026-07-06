#include "highs/Highs.h"
#include <iostream>
#include <vector>

int main() {
    Highs highs;
    // 关闭求解器内部冗长的求解日志，只看最终结果
    highs.setOptionValue("output_flag", false);

    HighsLp lp;
    lp.num_col_ = 2; // 两个决策变量 x1, x2
    lp.num_row_ = 1; // 一个约束方程

    // 目标函数系数 (求极小值 z = -x1 - 2x2)
    lp.col_cost_ = {-1.0, -2.0};

    // 变量非负约束 (x1 >= 0, x2 >= 0)
    lp.col_lower_ = {0.0, 0.0};
    lp.col_upper_ = {kHighsInf, kHighsInf};

    // 约束方程边界 (x1 + x2 <= 4)
    lp.row_lower_ = {-kHighsInf};
    lp.row_upper_ = {4.0};

    // 约束矩阵 A 的稀疏 CSC 格式
    lp.a_matrix_.format_ = MatrixFormat::kColwise;
    lp.a_matrix_.start_ = {0, 1, 2};
    lp.a_matrix_.index_ = {0, 0};
    lp.a_matrix_.value_ = {1.0, 1.0};

    // 传递模型并执行求解
    if (highs.passModel(lp) != HighsStatus::kOk) {
        std::cerr << "模型加载失败" << std::endl;
        return 1;
    }
    
    highs.run();

    // 结果校验与输出
    if (highs.getModelStatus() == HighsModelStatus::kOptimal) {
        const HighsSolution& solution = highs.getSolution();
        std::cout << "=======================================" << std::endl;
        std::cout << "HiGHS 线性规划求解成功！" << std::endl;
        std::cout << "最优目标函数值 z = " << highs.getObjectiveValue() << std::endl;
        std::cout << "决策变量最优解：" << std::endl;
        std::cout << "x[1] = " << solution.col_value[0] << std::endl;
        std::cout << "x[2] = " << solution.col_value[1] << std::endl;
        std::cout << "=======================================" << std::endl;
    }

    return 0;
}