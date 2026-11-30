# History

The history of the Karatsuba Algorithm does not start with him itself.
Back in 1960 soviet mathematician Kolmogorov held
a seminar at the Moscow State University, where he stated the $\Omega(n^2)$
conjecture.  
What is interesting is that a few days later, a 23 year old student, found an
algorithm that multiplies two n digit numbers in $O(n^{log_23})$ steps,
debunking the conjecture. This young student was Karatsuba.
Kolmogorov communicated the discovery at the next meeting of the seminar. 
Then he gave some lectures of the Karatsuba result at conferences all over the world and published the method in 1962 together with Yuri Ofman, listing Karatsuba and Ofman as the authors.
Karatsuba only became aware of the paper when he received reprints from the publisher.

## Why was the algorithm needed

The algorithm was developed to optimize the multiplication of large numbers. Instead of using the traditional method which requires the use of more resources, Karatsuba's algorithm does the same job using only three multiplications of smaller numbers.
And since the operands involved in the multiplication have smaller digits, the same method can be applied recursively, making the process more efficient.

## Speed and limits

The time complexity of the Karatsuba algorithm is $O(n^{log_23})$. But even though it's highly efficient for multiplying large numbers, it becomes inefficient for small inputs, where the standard multiplication algorithm is faster. The limitations are due to overhead of additions, subtractions and recursive calls required by the Karatsuba's algorithm.

### Sources used

[Wikipedia on karatsuba](https://en.wikipedia.org/wiki/Karatsuba_algorithm)  
[Original paper translated in english](KaratsubaOfman.pdf)
