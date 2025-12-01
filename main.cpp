#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <stdexcept>

using namespace std;

class NumberSystemConverter {
public:
    // 检查输入是否符合指定进制
    static bool isValidInput(const string& input, int base) {
        if (base < 2 || base > 36) return false;
        
        for (char c : input) {
            if (!isValidChar(c, base)) {
                return false;
            }
        }
        return true;
    }

    // 常用进制转换（二进制、八进制、十进制、十六进制）
    static string convertCommon(const string& input, int fromBase, int toBase) {
        if (fromBase < 2 || fromBase > 16 || toBase < 2 || toBase > 16) {
            throw invalid_argument("Common base conversion only supports 2, 8, 10, 16 bases");
        }
        
        return convertAny(input, fromBase, toBase);
    }

    // 任意进制转换（2-36进制）
    static string convertAny(const string& input, int fromBase, int toBase, int decimalPlaces = 10) {
        if (fromBase < 2 || fromBase > 36 || toBase < 2 || toBase > 36) {
            throw invalid_argument("Base must be between 2 and 36");
        }
        
        // 检查输入合法性
        size_t dotPos = input.find('.');
        string integerPart = (dotPos != string::npos) ? input.substr(0, dotPos) : input;
        string decimalPart = (dotPos != string::npos) ? input.substr(dotPos + 1) : "";
        
        if (!isValidInput(integerPart, fromBase) || !isValidInput(decimalPart, fromBase)) {
            throw invalid_argument("Input contains invalid characters");
        }
        
        // 转换整数部分
        string integerResult = convertIntegerPart(integerPart, fromBase, toBase);
        
        // 转换小数部分
        string decimalResult;
        if (!decimalPart.empty() && toBase != 1) {
            decimalResult = convertDecimalPart(decimalPart, fromBase, toBase, decimalPlaces);
        }
        
        return decimalResult.empty() ? integerResult : integerResult + "." + decimalResult;
    }

    // 显示原码、反码、补码（仅支持十进制整数）
    static void showBinaryCodes(const string& decimalInput, int bitWidth = 32) {
        if (!isValidInput(decimalInput, 10)) {
            throw invalid_argument("Input is not a valid decimal integer");
        }
        
        long long value = stoll(decimalInput);
        showBinaryCodes(value, bitWidth);
    }

    static void showBinaryCodes(long long value, int bitWidth = 32) {
        if (bitWidth < 1 || bitWidth > 64) {
            throw invalid_argument("Bit width must be between 1 and 64");
        }
        
        cout << "位宽: " << bitWidth << endl;
        
        // 计算原码
        vector<bool> original(bitWidth, false);
        long long temp = abs(value);
        int index = bitWidth - 1;
        
        while (temp > 0 && index >= 0) {
            original[index] = (temp % 2 == 1);
            temp /= 2;
            index--;
        }
        
        // 设置符号位
        if (value < 0) {
            original[0] = true;
        }
        
        cout << "原码: ";
        printBinaryVector(original);
        
        // 计算反码
        vector<bool> onesComplement = original;
        if (value < 0) {
            for (int i = 1; i < bitWidth; i++) {
                onesComplement[i] = !onesComplement[i];
            }
        }
        
        cout << "反码: ";
        printBinaryVector(onesComplement);
        
        // 计算补码
        vector<bool> twoComplement = onesComplement;
        if (value < 0) {
            // 加1
            int carry = 1;
            for (int i = bitWidth - 1; i >= 1 && carry; i--) {
                if (twoComplement[i] && carry) {
                    twoComplement[i] = false;
                    carry = 1;
                } else {
                    twoComplement[i] = true;
                    carry = 0;
                }
            }
        }
        
        cout << "补码: ";
        printBinaryVector(twoComplement);
    }

    // 显示IEEE 754浮点数表示
    static void showIEEE754(double value) {
        cout << "IEEE 754 双精度浮点数表示:" << endl;
        
        // 使用联合体来访问二进制表示
        union {
            double d;
            unsigned long long ull;
        } u;
        
        u.d = value;
        
        // 提取符号位、指数位和尾数位
        bool sign = (u.ull >> 63) & 1;
        int exponent = ((u.ull >> 52) & 0x7FF) - 1023;
        unsigned long long mantissa = u.ull & 0xFFFFFFFFFFFFFULL;
        
        cout << "符号位: " << (sign ? 1 : 0) << " (" << (sign ? "负" : "正") << ")" << endl;
        cout << "指数位: 0x" << hex << ((u.ull >> 52) & 0x7FF) << dec << " (偏移后: " << exponent << ")" << endl;
        cout << "尾数位: 0x" << hex << mantissa << dec << endl;
        
        // 显示二进制字符串
        cout << "完整二进制表示: ";
        for (int i = 63; i >= 0; i--) {
            cout << ((u.ull >> i) & 1);
            if (i == 63 || i == 52) {
                cout << " ";
            }
        }
        cout << endl;
        
        cout << "格式: [符号位] [指数位(11位)] [尾数位(52位)]" << endl;
    }

    // 显示转换过程详解
    static void showConversionDetails(const string& input, int fromBase, int toBase, int decimalPlaces = 10) {
        if (fromBase < 2 || fromBase > 36 || toBase < 2 || toBase > 36) {
            throw invalid_argument("Base must be between 2 and 36");
        }
        
        size_t dotPos = input.find('.');
        string integerPart = (dotPos != string::npos) ? input.substr(0, dotPos) : input;
        string decimalPart = (dotPos != string::npos) ? input.substr(dotPos + 1) : "";
        
        if (!isValidInput(integerPart, fromBase) || !isValidInput(decimalPart, fromBase)) {
            throw invalid_argument("Input contains invalid characters");
        }
        
        cout << "转换过程详解:" << endl;
        cout << "源数值: " << input << " (" << fromBase << "进制)" << endl;
        cout << "目标进制: " << toBase << endl;
        cout << endl;
        
        // 整数部分转换详解
        cout << "整数部分转换 (" << integerPart << "):" << endl;
        cout << "方法: 除基取余法" << endl;
        
        string tempInteger = integerPart;
        vector<int> remainders;
        
        while (tempInteger != "0") {
            pair<string, int> divResult = divideString(tempInteger, fromBase, toBase);
            remainders.push_back(divResult.second);
            tempInteger = divResult.first;
            
            cout << tempInteger << " = " << integerPart << " / " << toBase << ", 余数: " << divResult.second << " (" << intToChar(divResult.second) << ")" << endl;
        }
        
        reverse(remainders.begin(), remainders.end());
        cout << "余数逆序排列: ";
        for (int r : remainders) {
            cout << intToChar(r) << " ";
        }
        cout << endl;
        
        // 小数部分转换详解
        if (!decimalPart.empty() && toBase != 1) {
            cout << endl;
            cout << "小数部分转换 (" << decimalPart << "):" << endl;
            cout << "方法: 乘基取整法" << endl;
            
            string tempDecimal = decimalPart;
            vector<int> integers;
            
            for (int i = 0; i < decimalPlaces; i++) {
                pair<string, int> mulResult = multiplyString(tempDecimal, fromBase, toBase);
                integers.push_back(mulResult.second);
                tempDecimal = mulResult.first;
                
                cout << "第 " << (i + 1) << " 步: " << tempDecimal << " = " << decimalPart << " * " << toBase << ", 整数部分: " << mulResult.second << " (" << intToChar(mulResult.second) << ")" << endl;
                
                if (tempDecimal == "0") {
                    break;
                }
            }
            
            cout << "整数部分顺序排列: ";
            for (int r : integers) {
                cout << intToChar(r) << " ";
            }
            cout << endl;
        }
        
        cout << endl;
        string result = convertAny(input, fromBase, toBase, decimalPlaces);
        cout << "最终结果: " << result << " (" << toBase << "进制)" << endl;
    }

private:
    // 检查字符是否符合指定进制
    static bool isValidChar(char c, int base) {
        if (isdigit(c)) {
            return (c - '0') < base;
        } else if (isalpha(c)) {
            c = toupper(c);
            return (c - 'A' + 10) < base;
        }
        return false;
    }

    // 字符转换为整数
    static int charToInt(char c) {
        if (isdigit(c)) {
            return c - '0';
        } else if (isalpha(c)) {
            c = toupper(c);
            return c - 'A' + 10;
        }
        return -1;
    }

    // 整数转换为字符
    static char intToChar(int i) {
        if (i >= 0 && i <= 9) {
            return '0' + i;
        } else if (i >= 10 && i <= 35) {
            return 'A' + (i - 10);
        }
        return '?';
    }

    // 字符串表示的大整数转换为十进制（用于中间计算）
    static string convertToDecimal(const string& input, int fromBase) {
        string result = "0";
        
        for (char c : input) {
            int digit = charToInt(c);
            
            // 结果 = 结果 * fromBase + digit
            result = multiplyStringByInt(result, fromBase);
            result = addStringAndInt(result, digit);
        }
        
        return result;
    }

    // 十进制字符串转换为指定进制
    static string convertFromDecimal(const string& decimalInput, int toBase) {
        if (decimalInput == "0") {
            return "0";
        }
        
        string result;
        string temp = decimalInput;
        
        while (temp != "0") {
            pair<string, int> divResult = divideStringByInt(temp, toBase);
            result += intToChar(divResult.second);
            temp = divResult.first;
        }
        
        reverse(result.begin(), result.end());
        return result;
    }

    // 转换整数部分
    static string convertIntegerPart(const string& integerPart, int fromBase, int toBase) {
        if (integerPart == "0") {
            return "0";
        }
        
        // 优化路径：如果fromBase或toBase是10，则直接转换
        if (fromBase == 10) {
            return convertFromDecimal(integerPart, toBase);
        } else if (toBase == 10) {
            return convertToDecimal(integerPart, fromBase);
        } else {
            // 先转换为十进制，再转换为目标进制
            string decimal = convertToDecimal(integerPart, fromBase);
            return convertFromDecimal(decimal, toBase);
        }
    }

    // 转换小数部分
    static string convertDecimalPart(const string& decimalPart, int fromBase, int toBase, int decimalPlaces) {
        string result;
        string temp = decimalPart;
        
        for (int i = 0; i < decimalPlaces; i++) {
            // 小数部分 * toBase
            string product = multiplyStringByInt(temp, toBase);
            
            // 分离整数部分和小数部分
            size_t dotPos = product.find('.');
            string integerPart = (dotPos != string::npos) ? product.substr(0, dotPos) : product;
            string newDecimalPart = (dotPos != string::npos) ? product.substr(dotPos + 1) : "";
            
            // 整数部分转换为目标进制的一位
            int digit = stoi(integerPart);
            result += intToChar(digit);
            
            // 更新小数部分
            temp = newDecimalPart;
            
            // 如果小数部分为0，提前结束
            if (temp == "0") {
                break;
            }
        }
        
        return result;
    }

    // 字符串表示的大整数乘以整数
    static string multiplyStringByInt(const string& num, int multiplier) {
        string result;
        int carry = 0;
        
        for (int i = num.size() - 1; i >= 0; i--) {
            int digit = num[i] - '0';
            int product = digit * multiplier + carry;
            
            result.push_back((product % 10) + '0');
            carry = product / 10;
        }
        
        while (carry > 0) {
            result.push_back((carry % 10) + '0');
            carry /= 10;
        }
        
        reverse(result.begin(), result.end());
        
        // 移除前导零
        size_t firstNonZero = result.find_first_not_of('0');
        if (firstNonZero == string::npos) {
            return "0";
        }
        
        return result.substr(firstNonZero);
    }

    // 字符串表示的大整数加上整数
    static string addStringAndInt(const string& num, int addend) {
        string result;
        int carry = addend;
        
        for (int i = num.size() - 1; i >= 0 || carry > 0; i--) {
            int digit = (i >= 0) ? (num[i] - '0') : 0;
            int sum = digit + carry;
            
            result.push_back((sum % 10) + '0');
            carry = sum / 10;
        }
        
        reverse(result.begin(), result.end());
        return result;
    }

    // 字符串表示的大整数除以整数，返回商和余数
    static pair<string, int> divideStringByInt(const string& num, int divisor) {
        string quotient;
        int remainder = 0;
        
        for (char c : num) {
            int digit = c - '0';
            int current = remainder * 10 + digit;
            
            quotient.push_back((current / divisor) + '0');
            remainder = current % divisor;
        }
        
        // 移除前导零
        size_t firstNonZero = quotient.find_first_not_of('0');
        if (firstNonZero == string::npos) {
            quotient = "0";
        } else {
            quotient = quotient.substr(firstNonZero);
        }
        
        return make_pair(quotient, remainder);
    }

    // 用于转换过程详解的除法
    static pair<string, int> divideString(const string& num, int fromBase, int toBase) {
        string decimal = convertToDecimal(num, fromBase);
        return divideStringByInt(decimal, toBase);
    }

    // 用于转换过程详解的乘法
    static pair<string, int> multiplyString(const string& num, int fromBase, int toBase) {
        string decimal = convertToDecimal(num, fromBase);
        string product = multiplyStringByInt(decimal, toBase);
        
        size_t dotPos = product.find('.');
        string integerPart = (dotPos != string::npos) ? product.substr(0, dotPos) : product;
        string decimalPart = (dotPos != string::npos) ? product.substr(dotPos + 1) : "";
        
        return make_pair(decimalPart, stoi(integerPart));
    }

    // 打印二进制向量
    static void printBinaryVector(const vector<bool>& binary) {
        for (bool bit : binary) {
            cout << (bit ? '1' : '0');
        }
        cout << endl;
    }
};

// 显示菜单
void showMenu() {
    cout << "==========================================" << endl;
    cout << "        Universal Number System Converter v1.0" << endl;
    cout << "==========================================" << endl;
    cout << "1. Common Base Conversion (2/8/10/16)" << endl;
    cout << "2. Arbitrary Base Conversion (2-36)" << endl;
    cout << "3. Show Binary Codes (Original/One's Complement/Two's Complement)" << endl;
    cout << "4. Show IEEE 754 Floating Point Representation" << endl;
    cout << "5. Conversion Process Details" << endl;
    cout << "0. Exit Program" << endl;
    cout << "==========================================" << endl;
    cout << "Please select an operation: ";
}

// 常用进制转换功能
void commonConversion() {
    string input;
    int fromBase, toBase;
    
    cout << "Common Base Conversion (2/8/10/16)" << endl;
    cout << "Please enter the source number: ";
    cin >> input;
    
    cout << "Please enter the source base (2/8/10/16): ";
    cin >> fromBase;
    
    cout << "Please enter the target base (2/8/10/16): ";
    cin >> toBase;
    
    try {
        string result = NumberSystemConverter::convertCommon(input, fromBase, toBase);
        cout << "Conversion result: " << result << " (base " << toBase << ")" << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 任意进制转换功能
void anyConversion() {
    string input;
    int fromBase, toBase, decimalPlaces;
    
    cout << "Arbitrary Base Conversion (2-36)" << endl;
    cout << "Please enter the source number: ";
    cin >> input;
    
    cout << "Please enter the source base (2-36): ";
    cin >> fromBase;
    
    cout << "Please enter the target base (2-36): ";
    cin >> toBase;
    
    cout << "Please enter the number of decimal places (default 10): ";
    cin >> decimalPlaces;
    
    try {
        string result = NumberSystemConverter::convertAny(input, fromBase, toBase, decimalPlaces);
        cout << "Conversion result: " << result << " (base " << toBase << ")" << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 显示二进制编码功能
void showBinaryCodes() {
    string input;
    int bitWidth;
    
    cout << "Show Binary Codes (Original/One's Complement/Two's Complement)" << endl;
    cout << "Please enter a decimal integer: ";
    cin >> input;
    
    cout << "Please enter the bit width (1-64, default 32): ";
    cin >> bitWidth;
    
    try {
        NumberSystemConverter::showBinaryCodes(input, bitWidth);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 显示IEEE 754浮点数表示功能
void showIEEE754() {
    double input;
    
    cout << "Show IEEE 754 Floating Point Representation" << endl;
    cout << "Please enter a decimal floating point number: ";
    cin >> input;
    
    try {
        NumberSystemConverter::showIEEE754(input);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 转换过程详解功能
void conversionDetails() {
    string input;
    int fromBase, toBase, decimalPlaces;
    
    cout << "Conversion Process Details" << endl;
    cout << "Please enter the source number: ";
    cin >> input;
    
    cout << "Please enter the source base (2-36): ";
    cin >> fromBase;
    
    cout << "Please enter the target base (2-36): ";
    cin >> toBase;
    
    cout << "Please enter the number of decimal places (default 10): ";
    cin >> decimalPlaces;
    
    try {
        NumberSystemConverter::showConversionDetails(input, fromBase, toBase, decimalPlaces);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

int main() {
    int choice;
    
    while (true) {
        showMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                commonConversion();
                break;
            case 2:
                anyConversion();
                break;
            case 3:
                showBinaryCodes();
                break;
            case 4:
                showIEEE754();
                break;
            case 5:
                conversionDetails();
                break;
            case 0:
                cout << "Thank you for using the Universal Number System Converter!" << endl;
                return 0;
            default:
                cout << "Invalid selection, please try again." << endl;
                break;
        }
        
        cout << endl;
        system("pause");
        system("cls");
    }
    
    return 0;
}
