from random import *
from math import *

colour_all = ["красный", "оранжевый", "желтый", "зеленый", "голубой", "синий", "фиолетовый"]
obj_count = ["circle", "rectangle", "triangle"]
obj = {"circle":[[0, 0], 0],
       "rectangle":[[0, 0], [0, 0]],
       "triangle":[[0, 0], [0, 0], [0, 0]]}

def coordinate(n):
    if n == 0: return Circle([[0, 0], 0], n)
    if n == 1: return Rectangle([[0, 0], [0, 0]], n)
    if n == 2: return Triangle([[0, 0], [0, 0], [0, 0]], n)

def Circle(fl, n):
    x = randrange(-10, 10)
    y = randrange(-10, 10)
    radium = randrange(5)+1
    fl[0][0] = x
    fl[0][1] = y
    fl[1] = radium
    square_circle = pi*fl[1]**2
    perimeter_circle = 2*pi*fl[1]
    #fl_final = [coordinates, square, perimeter, colour, figure]
    fl_final = [fl, round(square_circle, 3), round(perimeter_circle, 3), colour_all[randrange(len(colour_all))], list(obj.keys())[n]]
    return fl_final

def Rectangle(fl, n):
    for i in range(2):
        x = randrange(-10, 10)
        y = randrange(-10, 10)
        fl[i][0] = x
        fl[i][1] = y
    square_rectangle = abs(fl[0][0]-fl[1][0]) * abs(fl[0][1]-fl[1][1])
    perimeter_rectangle = abs(fl[0][0] - fl[1][0]) * abs(fl[0][1] - fl[1][1])
    fl_final = [fl, round(square_rectangle, 3), round(perimeter_rectangle, 3), colour_all[randrange(len(colour_all))], list(obj.keys())[n]]
    return fl_final

def Triangle(fl, n):
    for i in range(3):
        x = randrange(-10, 10)
        y = randrange(-10, 10)
        fl[i][0] = x
        fl[i][1] = y
    square_triangle = abs((fl[1][0] - fl[0][0]) * (fl[2][1] - fl[0][1]) -
                 (fl[2][0] - fl[0][0]) * (fl[1][1] - fl[0][1])) / 2
    perimeter_triangle = (hypot(fl[1][0] - fl[0][0], fl[1][1] - fl[0][1]) +
                         hypot(fl[2][0] - fl[1][0], fl[2][1] - fl[1][1]) +
                         hypot(fl[0][0] - fl[2][0], fl[0][1] - fl[2][1]))
    fl_final = [fl, round(square_triangle, 3), round(perimeter_triangle, 3), colour_all[randrange(len(colour_all))], list(obj.keys())[n]]
    return fl_final