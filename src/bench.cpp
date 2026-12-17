#include <iostream>
#include <fstream>
#include <random>
#include <chrono>
#include <iomanip>
#include "karatsuba.hpp"

using namespace std;

static LimbBuffer makeRandom(size_t n, mt19937_64& rng) {  //function to build a random LimbBuffer
  LimbBuffer x(n);
  x.resize(n);
  for (size_t i = 0; i < n; ++i) x.data()[i] = rng();   //every limb has a random value 
  if (x.data()[n - 1] == 0) x.data()[n - 1] = 1;
  return x;
}

static bool same(const LimbBuffer& x, const LimbBuffer& y) {
  if (x.length != y.length) return false;
  for (size_t i = 0; i < x.length; ++i)
    if (x.data()[i] != y.data()[i]) return false;
  return true;
}

int main() {
  random_device rd; // function of the random library to generate said seed 
  uint64_t seed = (uint64_t(rd()) << 32) ^ rd();   // generates a random seed everytime, like the one minecraft uses 
  mt19937_64 rng(seed);

  ofstream out("benchmarks.txt");  //write to output 
  out << "seed: " << seed << "\n"; //displaying the seed allows you to run the same test again 
  out << "cutoff: " << greatest_cutoff << "\n\n"; // karatsuba fails and goes back to standard multiply
  out <<  "Legend:\n- na -> size of random number a in limbs \n- nb -> size of random number b in limbs\n- *_time -> time taken by the algorithm\n- *_ops -> operations performed\n";
  out << "- depth -> deepest level of recursion\n- allocs -> how many time memory was allocated by karatsuba\n- match -> if both algorithms produced the same result\n";
  out << "\nNote that the size of the numbers is being displayed rather than the number\nitself as those numbers can have a lot of digits.\n";
  out << "You can multiply na by 64 to get the number of bits. The actual value is also not printed as\nthe algorithm depends on the size rather than the number size\n\n\n";
  // out <<  "na\tnb\tbasic_time\tkara_time\tbasic_ops\tkara_ops\tdepth\tallocs\tmatch\n";

  out << left 
      << setw(6)  << "na"
      << setw(6)  << "nb"
      << setw(11) << "basic_time"
      << setw(11) << "kara_time"
      << setw(12) << "basic_ops"
      << setw(12) << "kara_ops"
      << setw(8)  << "depth"
      << setw(8)  << "allocs"
      << setw(10) << "match" << "\n";


/*
 na = random number a 
 nb = random number b 
 _time = time taken by said algorithm
 _ops = how many operations were performed by the algorithm 
 */

  int bad = 0;
  for (int t = 0; t < 30; ++t) {
    size_t na = 1 + rng() % 2000;        // random sizes from 1 to 2000 for first numner 
    size_t nb = 1 + rng() % 2000;         
    LimbBuffer a = makeRandom(na, rng);
    LimbBuffer b = makeRandom(nb, rng);

    heritage::MultiplicationMetrics mb, mk;
    LimbBuffer rb, rk;
    {
      heritage::ScopedTimer timer(mb.elapsed_us);
      rb = basicMultiply(a, b, mb);
    }
    {
      heritage::ScopedTimer timer(mk.elapsed_us);
      rk = multiply(a, b, mk);
    }

    bool ok = same(rb, rk);
    if (!ok) ++bad;
    /*out << na << "\t" << nb << "\t" << mb.elapsed_us << "\t" << mk.elapsed_us << "\t" << mb.limb_ops << "\t" << mk.limb_ops << "\t" << mk.max_depth << "\t" << mk.alloc_count << "\t"
        << (ok ? "OK" : "MISMATCH") << "\n";*/ 

    out << left
        << setw(6)  << na
        << setw(6)  << nb
        << setw(11) << mb.elapsed_us
        << setw(11) << mk.elapsed_us
        << setw(12) << mb.limb_ops
        << setw(12) << mk.limb_ops
        << setw(8)  << mk.max_depth
        << setw(8)  << mk.alloc_count
        << setw(10) << (ok ? "OK" : "MISMATCH") << "\n";
  }

  out << "\nmismatches: " << bad << "\n";
  cout << "done, see benchmarks.txt (mismatches: " << bad << ")\n";
  return bad == 0 ? 0 : 1;
}
