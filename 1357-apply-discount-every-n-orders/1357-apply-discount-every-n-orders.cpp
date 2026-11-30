#include <vector>

using namespace std;

class Cashier {
private:
    int n;
    int count = 0;
    double multiplier;
    int price[201] = {0};

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->multiplier = (100.0 - discount) / 100.0;
        
        for (size_t i = 0; i < products.size(); ++i) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        double total = 0.0;
        
        for (size_t i = 0; i < product.size(); ++i) {
            total += price[product[i]] * amount[i];
        }
        
        if (++count % n == 0) {
            return total * multiplier;
        }
        
        return total;
    }
};


/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */