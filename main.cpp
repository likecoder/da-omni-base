#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

// 辅助函数：判断字符是否属于指定进制
bool isValidChar(char c, int base) {
    if (isdigit(c)) {
        return (c - '0') < base;
    } else if (isalpha(c)) {
        c = toupper(c);
        return (c - 'A' + 10) < base;
    }
    return false;
}

// 辅助函数：将字符转换为对应的数值
int charToValue(char c) {
    if (isdigit(c)) {
        return c - '0';
    } else if (isalpha(c)) {
        c = toupper(c);
        return c - 'A' + 10;
    }
    return -1;
}

// 辅助函数：将数值转换为对应的字符
char valueToChar(int value) {
    if (value >= 0 && value <= 9) {
        return '0' + value;
    } else if (value >= 10 && value <= 35) {
        return 'A' + (value - 10);
    }
    return '?';
}

// 大数除法：字符串表示的数除以一个整数，返回商和余数
pair<string, int> divideBigNumber(const string& number, int divisor) {
    string quotient;
    int remainder = 0;
    bool leadingZero = true;

    for (char c : number) {
        int current = remainder * 10 + charToValue(c);
        int q = current / divisor;
        remainder = current % divisor;

        if (q != 0 || !leadingZero) {
            quotient.push_back(valueToChar(q));
            leadingZero = false;
        }
    }

    if (quotient.empty()) {
        quotient = "0";
    }

    return {quotient, remainder};
}

// 大数乘法：字符串表示的数乘以一个整数
string multiplyBigNumber(const string& number, int multiplier) {
    string result;
    int carry = 0;

    for (int i = number.size() - 1; i >= 0; --i) {
        int current = charToValue(number[i]) * multiplier + carry;
        result.push_back(valueToChar(current % 10));
        carry = current / 10;
    }

    while (carry > 0) {
        result.push_back(valueToChar(carry % 10));
        carry /= 10;
    }

    reverse(result.begin(), result.end());
    return result;
}

// 大数加法：字符串表示的数加上一个整数
string addBigNumber(const string& number, int addend) {
    string result = number;
    int carry = addend;
    int i = result.size() - 1;

    while (carry > 0 && i >= 0) {
        int current = charToValue(result[i]) + carry;
        result[i] = valueToChar(current % 10);
        carry = current / 10;
        --i;
    }

    while (carry > 0) {
        result.insert(result.begin(), valueToChar(carry % 10));
        carry /= 10;
    }

    return result;
}

// 将任意进制数转换为十进制（大数处理）
string anyBaseToDecimal(const string& number, int base, bool& success, string& steps) {
    success = true;
    steps.clear();
    string decimal = "0";

    // 检查输入合法性
    for (char c : number) {
        if (!isValidChar(c, base)) {
            success = false;
            return "";
        }
    }

    // 整数部分转换：按位加权求和
    steps += "整数部分转换（按位加权求和）：\n";
    for (int i = 0; i < number.size(); ++i) {
        char c = number[i];
        int value = charToValue(c);
        steps += "  第" + to_string(i + 1) + "位：" + string(1, c) + "(" + to_string(value) + ") * " + to_string(base) + "^" + to_string(number.size() - i - 1);
        
        // 计算当前位的权重：base^(number.size()-i-1)
        string weight = "1";
        for (int j = 0; j < number.size() - i - 1; ++j) {
            weight = multiplyBigNumber(weight, base);
        }
        
        // 计算当前位的值：value * weight
        string currentValue = multiplyBigNumber(weight, value);
        steps += " = " + currentValue + "\n";
        
        // 累加到位数
        decimal = addBigNumber(decimal, stoi(currentValue)); // 注意：这里stoi可能有问题，后续需要改进
    }
    steps += "  总和：" + decimal + "\n";

    return decimal;
}

// 将十进制数转换为任意进制（大数处理）
string decimalToAnyBase(const string& decimal, int base, bool& success, string& steps) {
    success = true;
    steps.clear();

    if (decimal.empty() || decimal == "0") {
        return "0";
    }

    string number = decimal;
    string result;
    vector<int> remainders;

    steps += "整数部分转换（除基取余法）：\n";
    while (number != "0") {
        auto [quotient, remainder] = divideBigNumber(number, base);
        remainders.push_back(remainder);
        steps += "  " + number + " ÷ " + to_string(base) + " = " + quotient + " 余数 " + to_string(remainder) + "\n";
        number = quotient;
    }

    // 逆序余数得到结果
    reverse(remainders.begin(), remainders.end());
    for (int r : remainders) {
        result.push_back(valueToChar(r));
    }

    steps += "  逆序余数得到结果：" + result + "\n";
    return result;
}

// 小数部分转换：十进制小数转任意进制
string decimalFractionToAnyBase(const string& fraction, int base, int precision, bool& success, string& steps) {
    success = true;
    steps.clear();

    if (fraction.empty() || fraction == "0") {
        return "0";
    }

    string current = "0." + fraction;
    string result;
    int count = 0;

    steps += "小数部分转换（乘基取整法）：\n";
    while (count < precision && current != "0.0") {
        // 将小数乘以base
        string integerPart = current.substr(0, current.find('.'));
        string fractionPart = current.substr(current.find('.') + 1);
        
        // 模拟小数乘法
        string product = multiplyBigNumber(fractionPart, base);
        while (product.size() < fractionPart.size()) {
            product.insert(product.begin(), '0');
        }
        
        // 分离整数部分和小数部分
        string newIntegerPart = product.substr(0, 1); // 因为乘以base后整数部分最多一位
        string newFractionPart = product.substr(1);
        
        result.push_back(valueToChar(stoi(newIntegerPart)));
        steps += "  " + current + " × " + to_string(base) + " = " + newIntegerPart + "." + newFractionPart + "，取整：" + newIntegerPart + "\n";
        
        current = "0." + newFractionPart;
        count++;
    }

    steps += "  保留" + to_string(precision) + "位小数，结果：" + result + "\n";
    return result;
}

// 显示原码、反码、补码
void showBinaryCodes(int decimal, int bitWidth) {
    if (decimal >= 0) {
        // 正数的原码、反码、补码相同
        string binary = "";
        int n = decimal;
        while (n > 0) {
            binary = (n % 2 == 0 ? "0" : "1") + binary;
            n /= 2;
        }
        // 补零到指定位宽
        while (binary.size() < bitWidth - 1) {
            binary = "0" + binary;
        }
        binary = "0" + binary; // 符号位为0
        
        cout << "原码：" << binary << endl;
        cout << "反码：" << binary << endl;
        cout << "补码：" << binary << endl;
    } else {
        // 负数的原码、反码、补码
        int absolute = -decimal;
        string binary = "";
        while (absolute > 0) {
            binary = (absolute % 2 == 0 ? "0" : "1") + binary;
            absolute /= 2;
        }
        // 补零到指定位宽-1位
        while (binary.size() < bitWidth - 1) {
            binary = "0" + binary;
        }
        
        // 原码：符号位为1
        string original = "1" + binary;
        cout << "原码：" << original << endl;
        
        // 反码：符号位不变，其余位取反
        string onesComplement = "1";
        for (int i = 1; i < original.size(); ++i) {
            onesComplement += (original[i] == '0' ? "1" : "0");
        }
        cout << "反码：" << onesComplement << endl;
        
        // 补码：反码加1
        string twosComplement = onesComplement;
        int carry = 1;
        for (int i = twosComplement.size() - 1; i >= 0 && carry > 0; --i) {
            if (twosComplement[i] == '1') {
                twosComplement[i] = '0';
            } else {
                twosComplement[i] = '1';
                carry = 0;
            }
        }
        cout << "补码：" << twosComplement << endl;
    }
}

// 显示IEEE754浮点数表示
void showIEEE754(float f) {
    unsigned int* p = reinterpret_cast<unsigned int*>(&f);
    unsigned int bits = *p;
    
    // 符号位
    int sign = (bits >> 31) & 1;
    // 指数位
    int exponent = (bits >> 23) & 0xFF;
    // 尾数位
    unsigned int mantissa = bits & 0x7FFFFF;
    
    cout << "IEEE754单精度浮点数表示：" << endl;
    cout << "符号位：" << sign << " (0表示正数，1表示负数)" << endl;
    cout << "指数位：" << exponent << " (偏移量127，实际指数：" << (exponent - 127) << ")" << endl;
    cout << "尾数位：" << hex << mantissa << dec << " (二进制：";
    
    // 打印尾数位的二进制
    for (int i = 22; i >= 0; --i) {
        cout << ((mantissa >> i) & 1);
    }
    cout << ")" << endl;
}

// 主菜单
void showMenu() {
    cout << "========================================" << endl;
    cout << "          通用数制转换系统              " << endl;
    cout << "========================================" << endl;
    cout << "1. 基础进制转换（2/8/10/16进制）" << endl;
    cout << "2. 任意进制互转（2-36进制）" << endl;
    cout << "3. 显示计算机底层编码（原码/反码/补码）" << endl;
    cout << "4. 显示IEEE754浮点数表示" << endl;
    cout << "5. 退出程序" << endl;
    cout << "========================================" << endl;
    cout << "请选择功能：";
}

// 基础进制转换菜单
void showBaseConversionMenu() {
    cout << "========================================" << endl;
    cout << "          基础进制转换                  " << endl;
    cout << "========================================" << endl;
    cout << "1. 二进制转八进制" << endl;
    cout << "2. 二进制转十进制" << endl;
    cout << "3. 二进制转十六进制" << endl;
    cout << "4. 八进制转二进制" << endl;
    cout << "5. 八进制转十进制" << endl;
    cout << "6. 八进制转十六进制" << endl;
    cout << "7. 十进制转二进制" << endl;
    cout << "8. 十进制转八进制" << endl;
    cout << "9. 十进制转十六进制" << endl;
    cout << "10. 十六进制转二进制" << endl;
    cout << "11. 十六进制转八进制" << endl;
    cout << "12. 十六进制转十进制" << endl;
    cout << "13. 返回主菜单" << endl;
    cout << "========================================" << endl;
    cout << "请选择转换类型：";
}

int main() {
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        
        if (choice == 5) {
            cout << "感谢使用数制转换系统！" << endl;
            break;
        }
        
        switch (choice) {
            case 1: {
                // 基础进制转换
                int conversionChoice;
                while (true) {
                    showBaseConversionMenu();
                    cin >> conversionChoice;
                    
                    if (conversionChoice == 13) {
                        break;
                    }
                    
                    string number;
                    cout << "请输入要转换的数：";
                    cin >> number;
                    
                    bool success;
                    string steps;
                    string result;
                    
                    try {
                        switch (conversionChoice) {
                            case 1: // 二进制转八进制
                                result = anyBaseToDecimal(number, 2, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 8, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的二进制数不合法！" << endl;
                                }
                                break;
                            case 2: // 二进制转十进制
                                result = anyBaseToDecimal(number, 2, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的二进制数不合法！" << endl;
                                }
                                break;
                            case 3: // 二进制转十六进制
                                result = anyBaseToDecimal(number, 2, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 16, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的二进制数不合法！" << endl;
                                }
                                break;
                            case 4: // 八进制转二进制
                                result = anyBaseToDecimal(number, 8, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 2, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的八进制数不合法！" << endl;
                                }
                                break;
                            case 5: // 八进制转十进制
                                result = anyBaseToDecimal(number, 8, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的八进制数不合法！" << endl;
                                }
                                break;
                            case 6: // 八进制转十六进制
                                result = anyBaseToDecimal(number, 8, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 16, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的八进制数不合法！" << endl;
                                }
                                break;
                            case 7: // 十进制转二进制
                                result = decimalToAnyBase(number, 2, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的十进制数不合法！" << endl;
                                }
                                break;
                            case 8: // 十进制转八进制
                                result = decimalToAnyBase(number, 8, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的十进制数不合法！" << endl;
                                }
                                break;
                            case 9: // 十进制转十六进制
                                result = decimalToAnyBase(number, 16, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的十进制数不合法！" << endl;
                                }
                                break;
                            case 10: // 十六进制转二进制
                                result = anyBaseToDecimal(number, 16, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 2, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的十六进制数不合法！" << endl;
                                }
                                break;
                            case 11: // 十六进制转八进制
                                result = anyBaseToDecimal(number, 16, success, steps);
                                if (success) {
                                    string steps2;
                                    result = decimalToAnyBase(result, 8, success, steps2);
                                    steps += steps2;
                                    if (success) {
                                        cout << "转换结果：" << result << endl;
                                        cout << "转换步骤：\n" << steps << endl;
                                    } else {
                                        cout << "转换失败！" << endl;
                                    }
                                } else {
                                    cout << "输入的十六进制数不合法！" << endl;
                                }
                                break;
                            case 12: // 十六进制转十进制
                                result = anyBaseToDecimal(number, 16, success, steps);
                                if (success) {
                                    cout << "转换结果：" << result << endl;
                                    cout << "转换步骤：\n" << steps << endl;
                                } else {
                                    cout << "输入的十六进制数不合法！" << endl;
                                }
                                break;
                            default:
                                cout << "无效的选择！" << endl;
                        }
                    } catch (const exception& e) {
                        cout << "转换过程中出现错误：" << e.what() << endl;
                    }
                    
                    cout << "按回车键继续...";
                    cin.ignore();
                    cin.get();
                }
                break;
            }
            case 2: {
                // 任意进制互转
                int sourceBase, targetBase;
                string number;
                int precision = 10; // 默认保留10位小数
                
                cout << "请输入源进制（2-36）：";
                cin >> sourceBase;
                if (sourceBase < 2 || sourceBase > 36) {
                    cout << "源进制必须在2-36之间！" << endl;
                    break;
                }
                
                cout << "请输入目标进制（2-36）：";
                cin >> targetBase;
                if (targetBase < 2 || targetBase > 36) {
                    cout << "目标进制必须在2-36之间！" << endl;
                    break;
                }
                
                cout << "请输入要转换的数：";
                cin >> number;
                
                cout << "请输入小数部分保留位数（默认10）：";
                cin >> precision;
                
                try {
                    bool success;
                    string steps;
                    string integerPart, fractionPart, resultInteger, resultFraction;
                    
                    // 分离整数部分和小数部分
                    size_t dotPos = number.find('.');
                    if (dotPos != string::npos) {
                        integerPart = number.substr(0, dotPos);
                        fractionPart = number.substr(dotPos + 1);
                    } else {
                        integerPart = number;
                        fractionPart = "";
                    }
                    
                    // 转换整数部分
                    string decimalInteger = anyBaseToDecimal(integerPart, sourceBase, success, steps);
                    if (!success) {
                        cout << "输入的数不合法！" << endl;
                        break;
                    }
                    resultInteger = decimalToAnyBase(decimalInteger, targetBase, success, steps);
                    if (!success) {
                        cout << "转换失败！" << endl;
                        break;
                    }
                    
                    // 转换小数部分
                    if (!fractionPart.empty()) {
                        string decimalFraction = "0." + fractionPart;
                        resultFraction = decimalFractionToAnyBase(fractionPart, targetBase, precision, success, steps);
                        if (!success) {
                            cout << "小数部分转换失败！" << endl;
                            break;
                        }
                    }
                    
                    // 组合结果
                    string result = resultInteger;
                    if (!resultFraction.empty()) {
                        result += "." + resultFraction;
                    }
                    
                    cout << "转换结果：" << result << endl;
                    cout << "转换步骤：\n" << steps << endl;
                } catch (const exception& e) {
                    cout << "转换过程中出现错误：" << e.what() << endl;
                }
                
                cout << "按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            case 3: {
                // 显示计算机底层编码
                int decimal, bitWidth;
                cout << "请输入十进制整数：";
                cin >> decimal;
                cout << "请输入位宽（如8、16、32）：";
                cin >> bitWidth;
                
                showBinaryCodes(decimal, bitWidth);
                
                cout << "按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            case 4: {
                // 显示IEEE754浮点数表示
                float f;
                cout << "请输入浮点数：";
                cin >> f;
                
                showIEEE754(f);
                
                cout << "按回车键继续...";
                cin.ignore();
                cin.get();
                break;
            }
            default:
                cout << "无效的选择！" << endl;
        }
    }
    
    return 0;
}
