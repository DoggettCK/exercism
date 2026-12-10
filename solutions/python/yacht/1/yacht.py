YACHT = 'yacht'
ONES = 'ones'
TWOS = 'twos'
THREES = 'threes'
FOURS = 'fours'
FIVES = 'fives'
SIXES = 'sixes'
FULL_HOUSE = 'full_house'
FOUR_OF_A_KIND = 'four_of_a_kind'
LITTLE_STRAIGHT = 'little_straight'
BIG_STRAIGHT = 'big_straight'
CHOICE = 'choice'


def score(dice, category):
    if category == YACHT:
        if len(set(dice)) == 1:
            return 50
        return 0
    if category == ONES:
        return sum(1 for x in dice if x == 1)
    if category == TWOS:
        return sum(2 for x in dice if x == 2)
    if category == THREES:
        return sum(3 for x in dice if x == 3)
    if category == FOURS:
        return sum(4 for x in dice if x == 4)
    if category == FIVES:
        return sum(5 for x in dice if x == 5)
    if category == SIXES:
        return sum(6 for x in dice if x == 6)
    if category == FULL_HOUSE:
        rolled = set(dice)
        if len(rolled) != 2:
            return 0
        first = rolled.pop()
        if sum(1 for x in dice if x == first) in [2, 3]:
            return sum(dice)
        return 0
    if category == FOUR_OF_A_KIND:
        rolled = set(dice)

        if len(rolled) == 1:
            return 4 * rolled.pop()

        if len(rolled) != 2:
            return 0

        first = rolled.pop()
        first_sum = sum(1 for x in dice if x == first)

        if first_sum == 4:
            return 4 * first
        if first_sum == 1:
            return 4 * rolled.pop()

        return 0
    if category == LITTLE_STRAIGHT:
        if set(dice) == {1, 2, 3, 4, 5}:
            return 30
        return 0
    if category == BIG_STRAIGHT:
        if set(dice) == {2, 3, 4, 5, 6}:
            return 30
        return 0
    if category == CHOICE:
        return sum(dice)
    return None
