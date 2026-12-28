

| Technique   | Description   |
|---|---|
|std::reduce   | C++ stdlib [std::reduce](https://en.cppreference.com/cpp/algorithm/reduce)   |
|Simple SIMD              | Simplistic reduction loop with std::experimental::simd types ([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/vector_reduce_simple.cpp#L54))                                                                             |
|Unfolded SIMD                         | Unfolded reduction with SIMD types([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/vector_reduce_simd.cpp#L46))                                                                                                                                                                                                                                                                                |
|Unfolded CPU                                      | Unfolded reduction with CPU ([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/cpu_reduce.cpp#L35))                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
|Intrinsics                                                  | Unfolded reduction with compiler intrinsics ([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/vector_reduce_double.c#L40))                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
|Varargs SIMD                                                            | SIMD types with a template varargs reduction ([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/vector_reduce_varargs_simd.cpp#L50))                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
|Simple SIMD              | Simplistic reduction loop with std::experimental::simd types ([code](https://github.com/AndrewOfC/vector_reduction/blob/822374d0c1ade93e67f4ebf6c6345d1734613e49/lib/vector_reduce_simple.cpp#L54))                                                                             |

![](../data/c8i.xlarge-3.png)

![](../data/c8a.xlarge-3.png)

![](../data/c7g.xlarge-3.png)

![](../data/apple-m4-3.png)

![](../data/unfolded_simd.png)
