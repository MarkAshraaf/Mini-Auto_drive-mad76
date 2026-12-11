import numpy as np

class QuadraticEquation:
    def __init__(self, a, b, c):
        self.a = a
        self.b = b
        self.c = c

    def solve(self):
        """
        Solves the quadratic equation ax^2 + bx + c = 0 for real roots.

        Returns:
            tuple: A tuple containing the two real roots (x1, x2)
        """
        d = self.b ** 2 - 4.0 * self.a * self.c
        if d < 0.0:
            return None # No real roots
        x1 = (-self.b + np.sqrt(d)) / (2.0 * self.a)
        x2 = (-self.b - np.sqrt(d)) / (2.0 * self.a)
        return (x1, x2)

    def __str__(self):
        return f"QuadraticEquation({self.a}*x^2 + {self.b}*x + {self.c} = 0)"

if __name__ == "__main__":
    eq = QuadraticEquation(1, -3, 2)
    print(eq)
    roots = eq.solve()
    print("The roots are:", roots)
