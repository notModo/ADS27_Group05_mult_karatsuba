<img width="835" height="285" alt="image" src="https://github.com/user-attachments/assets/993c894d-ef90-4393-9a8f-524409b270dd" /># History

The history of the Karatsuba algorithm does not start with Karatsuba himself.
Back in 1960, Soviet mathematician Andrey Kolmogorov held a seminar at Moscow
State University, where he stated the conjecture $\Omega(n^2)$. This conjecture
suggested that multiplying two n digit numbers necessarily required at least a
quadratic number of elementary operations.
What is interesting is that a few days later, a 23-year-old student found an
algorithm that multiplies two n digit numbers in  $O(n^{log_23})$ steps,
debunking the conjecture. This young student was Anatoly Karatsuba.
Kolmogorov communicated the discovery at the next meeting of the seminar. He
later gave lectures on Karatsuba's result at conferences around the world and, in
1962, published a paper containing the results of Karatsuba and Yuri Ofman,
listing both as the authors.
Karatsuba only became aware of the paper when he received reprints from the
publisher.

## Why was the algorithm needed

Interestingly, the need for a faster multiplication algorithm was not initially
obvious, since quadratic complexity was believed to be an unavoidable limitation
of multiplication.
The traditional multiplication algorithm had a time complexity of $\Theta(n^2)$,
and it was conjectured that no asymptotically faster algorithm could exist.
Karatsuba proved otherwise. His discovery not only reduced the time complexity from
$O(n^2)$ to approximately $O(n^{1.585})$,  but also demonstrated that very large
numbers could be multiplied more efficiently.
Instead of performing four multiplications when dividing the original numbers into
smaller parts, Karatsuba's algorithm performs only three.
Since the operands involved in these multiplications have fewer digits, the same
method can be applied recursively, making the entire process more efficient as
the input size increases.
The discovery was therefore important not only for practical computation but also
because it challenged an existing mathematical assumption and opened the way
for further research into faster multiplication algorithms.

## How did earlier methods shape its design?

The mathematical foundations of the Karatsuba algorithm can be traced to two
earlier techniques:

- Traditional grade school (long) multiplication.
- A well-known algebraic technique often referred to as Gauss's complex
multiplication trick.  

Traditional multiplication provides the foundation for splitting numbers into smaller
components and multiplying them separately.
Gauss's complex multiplication trick demonstrates how four multiplications can be
reduced to three by using additional additions and subtractions.
Karatsuba's algorithm applies a similar algebraic principle to integer multiplication
and combines it with a recursive divide-and-conquer approach.

## Why is the algorithm correct?

The Karatsuba algorithm is mathematically correct because it relies on a
fundamental algebraic identity that rearranges standard multiplication without
changing its mathematical value.  
  
Suppose we have two numbers:  
$x=aB+b$  
$y=cB+d$  
Where $B=10^m$ and a,b,c,d represent the higher and lower parts of the original
numbers.  
Using traditional multiplication:  
$xy=acB^2+(ad+bc)B+bd$  
This requires four multiplications:  

- ac
- ad
- bc
- bd  

However , Karatsuba observed that:  
$(a + b)(c + d) = ac + ad + bc + bd$  
Therefore:  
$ad + bc = (a + b)(c + d) − ac − bd$  
By defining:  

- $z_2=ac$
- $z_0=bd$
- $z_1= (a+b)(c+d)-z_2-z_0$  

The original multiplication can be written as:  
$xy=z_2B^2+z_1B+z_0$  
This produces exactly the same mathematical result while requiring only three
multiplications instead of four.  
The same identity remains valid at every recursive level. Once the numbers
become sufficiently small, ordinary multiplication is used as the base case.  
Therefore, the algorithm improves computational efficiency without compromising
the correctness of the result.

## Speed and limits

The time complexity of the Karatsuba algorithm can be derived from the
recurrence relation:  
$T(n)=3T(n/2)+\Theta(n)$  
The algorithm performs three recursive multiplications on approximately half-
sized inputs, while additions, subtractions and recombination require linear time.
By applying the Master Theorem:  
$T(n)=\Theta(n^{log_2 3})$  
Since:  
$log_2 3 \approx 1.585$  
The resulting time complexity is approximately:  
$\Theta(n^{1.585})$  
This represents a significant improvement over the quadratic time complexity of
traditional multiplication.  
However, even though Karatsuba's algorithm is highly efficient for multiplying
large numbers, it can become less efficient for small inputs, where standard
multiplication is often faster.  
This limitation is due to the overhead of additions, subtractions, splitting
operations and recursive calls required by the algorithm.  
For this reason, practical implementations often use a hybrid approach, switching
to traditional multiplication when the input size falls below a certain threshold.

## A pseudo code translation

What we said above can also be represented by the following pseudo code.

```c++
LimbBuffer multiply (LimbBuffer& A, LimbBuffer& B){
  if(A.length == 0 || B.length == 0) return LimbBuffer{}; // empty LimbBuffer
  size_t greatest = max(A.length, B.length);
  if(greatest <=1 ){
  return basicMultiply(A, B); //this performs basic multiplication
  }
  
  split = greatest/2;
  // Safe splitting using half-open intervals
    size_t i = min(split, A.length);
    size_t j = min(split, B.length);
   
  LimbBuffer A_high =  A[i : A.length]; // A from position split to the end;
  LimbBUffer B_high = B[j : B.length]; // B from position split to the end;
  LimbBuffer A_low =  A[0 : i]; // A from 0 to to position split;
  LimbBUffer B_low = B[0 : j]; // B from 0 to position split;
  
  

 // sums 
 LimbBuffer sum_A = A_high + A_low;
 LimbBuffer sum_B = B_high + B_low;

  // multiplications 

 LimbBuffer high_multiplication = multiply(A_high, B_high);
 LimbBuffer low_multiplication = multiply(A_low, B_low);
 sum_multiplication = multiply(sum_A, sum_B);
 

 // middle term 
  LimbBuffer mid = sum_multiplication - high_multiplication - low_multiplication;

  // result 
  LimbBuffer result(a.length + b.length);
  
  
  add low_multiplication in result at position 0;
  add mid in result at position split;
  add high_multiplication in result at position 2 * split;

 result = removeLeadingZeros(result);

return result;
}
```

### A look at some results

As stated above, karatsuba fails to win the competition against a normal
multiplication algorithm when the input **size** is too small.  
To further prove our point, we pasted down here some results obtained during
our benchmarks.  
Note that:  

- na = size of random number a in limbs
- nb = size of random number b in limbs  

And that time is expressed in microseconds

Where basic multiplication wins:

|na|nb|basic_time|kara_time|
|--|--|----------|---------|
|129|78|138.416|209.25|
|50|285|240.5|643.375|
|53|1856|1323.17|2108.38|

Where Karatsuba algorithm wins:

|na|nb|basic_time|kara_time|
|--|--|----------|---------|
|1435|1821|34230.8|12823.6|
|1102|1192|17367.2|7459.38|
|1684|1556|34806.9|12174.4|
|1815|1822|43929.4|14058.6|

Of course these results are not many, but including every run we took would
take up too much space. That's why we developed the `bench.cpp`, a main file
that returns the result of the two different algorithms with random sizes.

### Sources used

[Wikipedia on karatsuba](https://en.wikipedia.org/wiki/Karatsuba_algorithm)  
[Original paper translated in english](KaratsubaOfman.pdf)  
[Slides provided by the teacher of the course](https://didatticaonline.unitn.it/dol/course/view.php?id=44062)
