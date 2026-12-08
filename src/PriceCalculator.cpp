/******************************
* Автор:   Сатин              *
* Задание: Демо для хука      *
* Вариант: 1                  *
******************************/

#include <iostream>

using namespace std;

int main() {
  double maxDiscountPercent = 100.0;
  double price, discountPercent, discount, finalPrice;

  cout << "Enter the price: ";
  cin >> price;
  cout << "Enter the discount, %: ";
  cin >> discountPercent;

  discount = price * discountPercent / maxDiscountPercent;
  finalPrice = price - discount;

  cout << "Discount: " << discount
       << "\nFinal price: " << finalPrice;
  return 0;
}
