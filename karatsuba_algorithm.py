# Programming Assignment #1 Course "Algorithm specialization by stranford"

num1 = 3141592653589793238462643383279502884197169399375105820974944592
num2 = 2718281828459045235360287471352662497757247093699959574966967627

def karatsuba(x, y):
  if x < 10 or y < 10:
      return x*y

  n = max(len(str(x)), len(str(y)))

  half = n //2 
  power = 10**half
  
  a = x // power
  b = x % power
  c = y // power
  d = y % power
  
  bd = karatsuba(b , d)
  ac = karatsuba(a, c)
  ad_Plus_bc = karatsuba(a+b, c+d) - ac - bd
  
  return (ac * (10 ** (2 * half))) + (ad_Plus_bc * power) + bd

  
print(karatsuba(3141592653589793238462643383279502884197169399375105820974944592,2718281828459045235360287471352662497757247093699959574966967627))