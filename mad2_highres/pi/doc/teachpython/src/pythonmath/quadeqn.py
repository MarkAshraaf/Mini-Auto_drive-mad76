import numpy as np

def solve_quadeqn(a, b, c):
    """
    Solves the quadratic equation ax^2 + bx + c = 0 for real roots.

    Parameters:
        a (float): Coefficient of x^2
        b (float): Coefficient of x
        c (float): Constant term

    Returns:
        tuple: A tuple containing the two real roots (x1, x2)
    """
    d = b ** 2 - 4.0*a*c
    if d < 0.0:
        return ()
    x1 = (-b + np.sqrt(d)) / (2.0 * a)
    x2 = (-b - np.sqrt(d)) / (2.0 * a)
    return (x1, x2)

if __name__ == "__main__":
    a = 1.0
    b = -3.0
    c = 2.0
    roots = solve_quadeqn(a, b, c)
    print("The roots are:", roots)
