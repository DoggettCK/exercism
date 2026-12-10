from random import choices, randint, seed

class Robot:
    def __init__(self):
        self.name = self.generate_name()

    def reset(self):
        self.name = self.generate_name()

    def generate_name(self):
        seed()
        letters = ''.join(choices('ABCDEFGHIJKLMNOPQRSTUVWXYZ', k=2))
        digits = randint(0, 1000)
        
        return f'{letters}{digits:03}'

