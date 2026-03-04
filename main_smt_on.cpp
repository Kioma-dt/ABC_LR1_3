#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <chrono>
#include <vector>

double asm_add(double a, double b) {
    double result;
    asm volatile(
        "fldl %[x1];"
        "fldl %[x2];"
        "faddp;"
        "fstpl %[sum];"
        : [sum] "=m"(result)
        : [x1] "m"(a), [x2] "m"(b)
        : "st"
    );
    return result;

}

double asm_mul(double a, double b) {
    double result;
    asm volatile(
        "fldl %[x1];"
        "fldl %[x2];"
        "fmulp;"
        "fstpl %[mul];"
        : [mul] "=m"(result)
        : [x1] "m"(a), [x2] "m"(b)
        : "st"
    );
    return result;
}

double asm_div(double a, double b) {
    double result;
    asm volatile(
        "fldl %[x1];"
        "fldl %[x2];"
        "fdivp;"
        "fstpl %[div];"
        : [div] "=m"(result)
        : [x1] "m"(a), [x2] "m"(b)
        : "st"
    );
    return result;
}


double asm_cos(double a) {
    double result;
    asm volatile(
        "fldl %[x];"
        "fcos;"
        "fstpl %[cos];"
        : [cos] "=m"(result)
        : [x] "m" (a)
        : "st");
    return result;
}

int main(){
    double a, b, h, epsilon;

    std::cout << "Input a: "; 
    std::cin >> a;
    std::cout << "Input b: "; 
    std::cin >> b;
    std::cout << "Input h: "; 
    std::cin >> h;
    std::cout << "Input epsilon: ";
    std::cin >> epsilon;

    std::ofstream csv("data_smt_on.csv");
    csv << "Time,Iterations" << std::endl;

    std::cout << "\n" << std::setw(10) << "x" << std::setw(15) << "Y(x)" << std::setw(15) << "S(x)" << std::setw(10) << "n" << std::endl;
    std::cout << std::string(55, '-') << std::endl;

    for (double x = a; x <= b; x += h) {
        double y_x = -log(2 * sin(x / 2));
        double s_x = 0;
        int n = -1;

        auto start = std::chrono::high_resolution_clock::now();

        for (int k = 1; k <= 15000; k++) {
            double temp = asm_div(k, asm_cos(asm_mul(k, x)));
            s_x = asm_add(s_x, temp);

            if ((fabs(s_x - y_x) < epsilon) && (k > 0) && (n == -1)) {
                n = k;
            }

            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed = end - start;
            csv << elapsed.count() << "," << k << std::endl;
        }

        std::cout << std::fixed << std::setprecision(8) << std::setw(10) << x
             << std::setw(15) << y_x << std::setw(15) << s_x << std::setw(10) << n << std::endl;
    }

    csv.close();
}