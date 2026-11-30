"""
id of products[i], price of prices[i]

"""
class Cashier:

    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.discount = (100 - discount) / 100
        self.counter = 1
        self.n = n

        self.prices = {}

        for i in range(len(products)):
            self.prices[products[i]] = prices[i]
        

    def getBill(self, product: list[int], amount: list[int]) -> float:
        res = 0

        for i in range(len(product)):
            id, amt = product[i], amount[i]
            res += self.prices[id] * amt

        if self.counter == self.n:
            res *= self.discount
            self.counter = 1
        else:
            self.counter += 1

        return res
        


# Your Cashier object will be instantiated and called as such:
# obj = Cashier(n, discount, products, prices)
# param_1 = obj.getBill(product,amount)