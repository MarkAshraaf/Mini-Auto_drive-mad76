def hello_world():
    print("Hello world")

def hello(name):
    print("Hi", name, "!")
    print("How are you today?")
    if name == "Obelix":
        print("And how is Idefix?")


if __name__ == "__main__":
    hello_world()
    hello("Asterix")
    hello("Obelix")