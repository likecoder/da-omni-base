#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <limits>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// 设置UTF-8输出
void setupOutput() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// 工具函数：将字符转换为对应的数值
int charToValue(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    else if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    else if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    return -1; // 无效字符
}

// 工具函数：将数值转换为对应的字符
char valueToChar(int value) {
    if (value >= 0 && value <= 9)
        return '0' + value;
    else if (value >= 10 && value <= 35)
        return 'A' + (value - 10);
    return '?'; // 无效值
}

// 输入验证：检查字符串是否符合指定进制的格式
bool isValidNumber(const string& num, int base) {
    if (base < 2 || base > 36) return false;
    if (num.empty()) return false;
    
    // 检查正负号和小数点
    size_t start = 0;
    if (num[0] == '+' || num[0] == '-')
        start = 1;
    
    // 确保数字部分有效
    bool hasDigit = false;
    bool hasDot = false;
    for (size_t i = start; i < num.length(); i++) {
        if (num[i] == '.') {
            if (hasDot) return false; // 不允许多个小数点
            hasDot = true;
        } else {
            int value = charToValue(num[i]);
            if (value < 0 || value >= base) return false;
            hasDigit = true;
        }
    }
    
    return hasDigit; // 必须至少有一个数字
}

// 大数运算：字符串表示的十进制数除以整数
pair<string, int> divideDecimalString(const string& dividend, int divisor) {
    string result;
    int remainder = 0;
    
    for (char c : dividend) {
        int current = remainder * 10 + (c - '0');
        result += (current / divisor) + '0';
        remainder = current % divisor;
    }
    
    // 移除前导零
    size_t startPos = result.find_first_not_of('0');
    if (startPos == string::npos) return {"0", remainder};
    
    return {result.substr(startPos), remainder};
}

// 大数运算：字符串表示的十进制数乘以整数
string multiplyDecimalString(const string& num, int multiplier) {
    string result;
    int carry = 0;
    
    // 从右向左乘法
    for (auto it = num.rbegin(); it != num.rend(); ++it) {
        int current = (*it - '0') * multiplier + carry;
        result.push_back((current % 10) + '0');
        carry = current / 10;
    }
    
    // 处理剩余进位
    while (carry > 0) {
        result.push_back((carry % 10) + '0');
        carry /= 10;
    }
    
    reverse(result.begin(), result.end());
    return result;
}

// 大数运算：字符串表示的十进制数加上整数
string addDecimalString(const string& num, int addend) {
    string result = num;
    int carry = addend;
    
    // 从右向左加法
    for (auto it = result.rbegin(); it != result.rend() && carry > 0; ++it) {
        int current = (*it - '0') + carry;
        *it = (current % 10) + '0';
        carry = current / 10;
    }
    
    // 处理剩余进位
    while (carry > 0) {
        result.insert(result.begin(), (carry % 10) + '0');
        carry /= 10;
    }
    
    return result;
}

// 任意进制转十进制（处理小数）
double anyBaseToDecimal(const string& num, int base) {
    double result = 0.0;
    int sign = 1;
    size_t pos = 0;
    
    // 处理符号
    if (num[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (num[0] == '+') {
        pos = 1;
    }
    
    // 查找小数点
    size_t dotPos = num.find('.');
    size_t integerEnd = dotPos != string::npos ? dotPos : num.length();
    
    // 整数部分
    for (size_t i = pos; i < integerEnd; i++) {
        result = result * base + charToValue(num[i]);
    }
    
    // 小数部分
    if (dotPos != string::npos) {
        double fractionalWeight = 1.0 / base;
        for (size_t i = dotPos + 1; i < num.length(); i++) {
            result += charToValue(num[i]) * fractionalWeight;
            fractionalWeight /= base;
        }
    }
    
    return result * sign;
}

// 十进制整数转任意进制（使用大数除法）
string decimalIntegerToAnyBase(const string& decimal, int targetBase) {
    if (decimal == "0") return "0";
    
    string result;
    string current = decimal;
    
    while (current != "0") {
        auto [quotient, remainder] = divideDecimalString(current, targetBase);
        result.push_back(valueToChar(remainder));
        current = quotient;
    }
    
    reverse(result.begin(), result.end());
    return result;
}

// 十进制小数转任意进制（乘基取整法）
string decimalFractionToAnyBase(double fraction, int targetBase, int maxDigits = 10) {
    if (fraction == 0.0) return "";
    
    string result;
    for (int i = 0; i < maxDigits; i++) {
        fraction *= targetBase;
        int integerPart = static_cast<int>(floor(fraction));
        result.push_back(valueToChar(integerPart));
        fraction -= integerPart;
        if (fraction == 0.0) break;
    }
    return result;
}

// 任意进制互转（完整功能，包含小数）
string convertBase(const string& num, int sourceBase, int targetBase, int maxFractionDigits = 10) {
    try {
        // 验证输入
        if (!isValidNumber(num, sourceBase) || targetBase < 2 || targetBase > 36) {
            return "错误：无效的输入或进制";
        }
        
        // 处理符号
        string sign = (num[0] == '-') ? "-" : "";
        string absNum = (num[0] == '-' || num[0] == '+') ? num.substr(1) : num;
        
        // 拆分整数和小数部分
        size_t dotPos = absNum.find('.');
        string integerPart = dotPos != string::npos ? absNum.substr(0, dotPos) : absNum;
        string fractionPart = dotPos != string::npos ? absNum.substr(dotPos + 1) : "";
        
        // 整数部分转换
        string result;
        
        // 对于大整数，使用字符串大数运算
        if (sourceBase == 10) {
            result = decimalIntegerToAnyBase(integerPart, targetBase);
        } else {
            // 先转换为十进制字符串（使用字符串运算避免精度问题）
            string decimalStr = "0";
            for (char c : integerPart) {
                // decimalStr = decimalStr * sourceBase + charToValue(c)
                decimalStr = multiplyDecimalString(decimalStr, sourceBase);
                decimalStr = addDecimalString(decimalStr, charToValue(c));
            }
            
            result = decimalIntegerToAnyBase(decimalStr, targetBase);
        }
        
        // 小数部分转换
        if (!fractionPart.empty() && maxFractionDigits > 0) {
            double decimalFraction = 0.0;
            if (sourceBase == 10) {
                try {
                    decimalFraction = stod("0." + fractionPart);
                } catch (...) {
                    decimalFraction = 0.0;
                }
            } else {
                double weight = 1.0 / sourceBase;
                for (char c : fractionPart) {
                    decimalFraction += charToValue(c) * weight;
                    weight /= sourceBase;
                }
            }
            
            string convertedFraction = decimalFractionToAnyBase(decimalFraction, targetBase, maxFractionDigits);
            if (!convertedFraction.empty()) {
                result += "." + convertedFraction;
            }
        }
        }
    
    return sign + result;
} catch (const exception& e) {
        return "错误：转换过程中发生异常";
    }
}
}

// 显示原码、反码和补码
void showBinaryCodes(int decimal, int bits) {
    if (bits <= 0 || bits > 64) {
        cout << "错误：位宽必须在1到64之间" << endl;
        return;
    }
    
    cout << bits << "位二进制表示：" << endl;
    
    // 原码
    vector<char> originalCode(bits, '0');
    if (decimal < 0) {
        originalCode[0] = '1';
        decimal = -decimal;
    }
    
    for (int i = bits - 1; i > 0 && decimal > 0; i--) {
        originalCode[i] = (decimal % 2) + '0';
        decimal /= 2;
    }
    
    cout << "原码:  ";
    for (char c : originalCode) cout << c;
    cout << endl;
    
    // 反码
    vector<char> inverseCode = originalCode;
    if (inverseCode[0] == '1') { // 负数
        for (int i = 1; i < bits; i++) {
            inverseCode[i] = (inverseCode[i] == '0') ? '1' : '0';
        }
    }
    
    cout << "反码:  ";
    for (char c : inverseCode) cout << c;
    cout << endl;
    
    // 补码
    vector<char> complementCode = inverseCode;
    if (complementCode[0] == '1') { // 负数
        int carry = 1;
        for (int i = bits - 1; i > 0 && carry; i--) {
            int sum = (complementCode[i] - '0') + carry;
            complementCode[i] = (sum % 2) + '0';
            carry = sum / 2;
        }
    }
    
    cout << "补码:  ";
    for (char c : complementCode) cout << c;
    cout << endl;
}

// 显示IEEE754浮点数表示
void showIEEE754(double value) {
    try {
        // 安全实现，避免严格别名问题
        union {
            double d;
            unsigned long long ull;
        } converter;
        converter.d = value;
        unsigned long long bits = converter.ull;
        
        cout << "IEEE754 64位双精度浮点数表示：" << endl;
        cout << "符号位 (S): " << ((bits >> 63) & 1) << endl;
        cout << "指数位 (E): ";
        for (int i = 62; i >= 52; i--) {
            cout << ((bits >> i) & 1);
        }
        cout << endl;
        cout << "尾数位 (M): ";
        for (int i = 51; i >= 0; i--) {
            cout << ((bits >> i) & 1);
        }
        cout << endl;
        
        // 添加额外的解释信息
        int exponent = ((bits >> 52) & 0x7FF) - 1023;
        cout << "\n解释：" << endl;
        cout << "- 符号位: " << ((bits >> 63) & 1 ? "负数" : "正数") << endl;
        cout << "- 指数值: " << exponent << endl;
        cout << "- 规格化表示: (-1)^S × (1.M) × 2^E" << endl;
    } catch (const exception& e) {
        cout << "错误：无法解析浮点数格式" << endl;
    }
}
}

// 显示转换过程详解
void showConversionDetails(const string& num, int sourceBase, int targetBase, int maxFractionDigits = 10) {
    try {
        cout << "\n转换过程详解：" << endl;
        cout << "从基数 " << sourceBase << " 转换到基数 " << targetBase << endl;
        
        string integerPart = num;
        size_t dotPos = num.find('.');
        if (dotPos != string::npos) {
            integerPart = num.substr(0, dotPos);
        }
        
        // 移除符号
        string absInteger = (integerPart[0] == '-' || integerPart[0] == '+') ? integerPart.substr(1) : integerPart;
        
        // 整数部分转换步骤 - 使用字符串运算避免溢出
        cout << "整数部分转换步骤 (" << absInteger << ")：" << endl;
        
        // 如果是十进制，直接使用十进制字符串
        string decimalStr;
        if (sourceBase == 10) {
            decimalStr = absInteger;
        } else {
            // 转换为十进制字符串
            decimalStr = "0";
            for (char c : absInteger) {
                decimalStr = multiplyDecimalString(decimalStr, sourceBase);
                decimalStr = addDecimalString(decimalStr, charToValue(c));
            }
            cout << "  首先转换为十进制: " << absInteger << " (基数" << sourceBase << ") = " << decimalStr << " (基数10)" << endl;
        }
        
        // 使用大数除法显示转换步骤
        cout << "  然后从十进制转换到基数" << targetBase << "：" << endl;
        string temp = decimalStr;
        vector<int> remainders;
        
        if (temp == "0") {
            cout << "    0 ÷ " << targetBase << " = 0 余 0" << endl;
            remainders.push_back(0);
        } else {
            while (temp != "0") {
                auto [quotient, remainder] = divideDecimalString(temp, targetBase);
                remainders.push_back(remainder);
                cout << "    " << temp << " ÷ " << targetBase << " = " << quotient << " 余 " << remainder << endl;
                temp = quotient;
            }
        }
        
        cout << "  余数倒序排列得到：";
        reverse(remainders.begin(), remainders.end());
        for (int r : remainders) {
            cout << valueToChar(r);
        }
        cout << endl;
        
        // 小数部分转换步骤
        if (dotPos != string::npos && maxFractionDigits > 0) {
            string fractionPart = num.substr(dotPos + 1);
            cout << "\n小数部分转换步骤 (" << fractionPart << ")：" << endl;
            
            double fractionValue = 0.0;
            double weight = 1.0 / sourceBase;
            for (char c : fractionPart) {
                fractionValue += charToValue(c) * weight;
                weight /= sourceBase;
            }
            
            vector<char> fractionDigits;
            double tempFraction = fractionValue;
            
            cout << "  小数部分转换（乘基取整法）：" << endl;
            for (int i = 0; i < maxFractionDigits && tempFraction > 1e-10; i++) { // 使用小阈值避免精度问题
                double oldFraction = tempFraction;
                tempFraction *= targetBase;
                int intPart = static_cast<int>(floor(tempFraction));
                fractionDigits.push_back(valueToChar(intPart));
                cout << "    " << fixed << setprecision(10) << oldFraction << " × " << targetBase 
                     << " = " << tempFraction << "，整数部分为 " << intPart << " (" << valueToChar(intPart) << ")" << endl;
                tempFraction -= intPart;
            }
            
            cout << "  整数部分正序排列得到：";
            for (char d : fractionDigits) {
                cout << d;
            }
            if (fractionDigits.empty()) {
                cout << "0";
            }
            cout << endl;
        }
    } catch (const exception& e) {
        cout << "错误：无法显示详细转换过程" << endl;
    }
}

int main() {
    // 设置UTF-8输出
    setupOutput();
    
    cout << "=====================================" << endl;
    cout << "         通用数制转换系统           " << endl;
    cout << "=====================================" << endl;
    cout << "支持功能：" << endl;
    cout << "1. 二进制、八进制、十进制、十六进制转换" << endl;
    cout << "2. 2-36任意进制互转" << endl;
    cout << "3. 大数运算与高精度小数转换" << endl;
    cout << "4. 计算机底层编码展示" << endl;
    cout << "5. 转换过程详解" << endl;
    cout << "=====================================\n" << endl;
    
    while (true) {
        cout << "请选择功能：" << endl;
        cout << "1. 进制转换" << endl;
        cout << "2. 显示底层编码" << endl;
        cout << "3. 退出" << endl;
        
        int choice;
        cout << "输入选择: ";
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cout << "无效的选择，请重新输入 (1-3): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        if (choice == 3) {
            cout << "感谢使用数制转换系统，再见！" << endl;
            break;
        }
        
        if (choice == 1) {
            string num;
            int sourceBase, targetBase;
            int maxFractionDigits = 10;
            bool showDetails = false;
            
            // 清除输入缓冲区
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            cout << "请输入要转换的数字: ";
            getline(cin, num);
            
            cout << "请输入源进制 (2-36): ";
            while (!(cin >> sourceBase) || sourceBase < 2 || sourceBase > 36) {
                cout << "无效的进制，请重新输入 (2-36): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            cout << "请输入目标进制 (2-36): ";
            while (!(cin >> targetBase) || targetBase < 2 || targetBase > 36) {
                cout << "无效的进制，请重新输入 (2-36): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            cout << "请输入小数部分最大保留位数 (默认10): ";
            while (!(cin >> maxFractionDigits) || maxFractionDigits < 0) {
                cout << "无效的位数，请重新输入 (>=0): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            cout << "是否显示转换过程详解？(0=否, 1=是): ";
            while (!(cin >> showDetails)) {
                cout << "请输入0或1: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            if (isValidNumber(num, sourceBase)) {
                string result = convertBase(num, sourceBase, targetBase, maxFractionDigits);
                cout << "\n转换结果: " << result << endl;
                
                if (showDetails) {
                    showConversionDetails(num, sourceBase, targetBase, maxFractionDigits);
                }
            } else {
                cout << "错误：输入的数字不符合源进制的格式！" << endl;
            }
        } else if (choice == 2) {
            try {
            cout << "请选择编码类型：" << endl;
            cout << "1. 整数的原码、反码、补码" << endl;
            cout << "2. 浮点数的IEEE754表示" << endl;
            
            int codeChoice;
            cout << "输入选择: ";
            while (!(cin >> codeChoice) || codeChoice < 1 || codeChoice > 2) {
                cout << "无效的选择，请重新输入 (1-2): ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            if (codeChoice == 1) {
                int decimal;
                int bits;
                
                cout << "请输入十进制整数: ";
                while (!(cin >> decimal)) {
                    cout << "无效的整数，请重新输入: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                
                cout << "请输入位宽 (8, 16, 32, 64): ";
                while (!(cin >> bits) || (bits != 8 && bits != 16 && bits != 32 && bits != 64)) {
                    cout << "无效的位宽，请重新输入 (8, 16, 32, 64): ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                
                showBinaryCodes(decimal, bits);
            } else if (codeChoice == 2) {
                double value;
                
                cout << "请输入浮点数: ";
                while (!(cin >> value)) {
                    cout << "无效的浮点数，请重新输入: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                
                showIEEE754(value);
            }
        } catch (const exception& e) {
            cout << "错误：程序发生异常" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        }
        
        cout << "\n-------------------------------------\n" << endl;
    }
    
    return 0;
}