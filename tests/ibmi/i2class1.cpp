#include "i2class.h"

int main()
{

    AS400 as400(connStr.c_str());


#include "custmast.h"

    // Accumulate total of order values from all customers
    float totalOrdersValue = 0.0;
    packed(9, 2) totalOrdersValue92 = 0.0;
    custmast.setRecordFormat(custmast_rcd);
    custmast.open(READ_ONLY);
    while (custmast.read()) {
        totalOrdersValue += ordval;
        totalOrdersValue92 = totalOrdersValue92 + ordval;
    }
    custmast.close();

    printf("Total float orders value to 4 decimal points: %.4f\n", totalOrdersValue);
    std::cout << "Total packed(9,2) orders value {exact}: " << totalOrdersValue92 << '\n';
}