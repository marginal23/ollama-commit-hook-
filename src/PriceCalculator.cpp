/******************************
* Автор:   Сатин              *
* Задание: Демо для хука      *
* Вариант: 1                  *
******************************/

#include <iostream>

using namespace std;

int main() {
  double price, discountPercent, discount, finalPrice;

  cout << "Enter the price: ";
  cin >> price;
  cout << "Enter the discount, %: ";
  cin >> discountPercent;

  discount = price * discountPercent / 100.0;
  finalPrice = price - discount;

  cout << "Discount: " << discount
       << "\nFinal price: " << finalPrice;
  return 0;
}
