#pragma once
#include <vector>
#include <functional> //std::less
using std::vector;

template <typename E, typename C = std::less<>>
void merge(vector<E> &in, vector<E> &out, const C &less, int b, int m)
{
    int i = b; // index for first range
    int j = b + m;  // index for second range
    int n = in.size();
    int e1 = std::min(b + m, n); // compute actual ends
    int e2 = std::min(b + 2 * m, n);
    int k = b;
    while ((i < e1) && (j < e2)) // merge while both ranges have elements
    {
        if (!less(in[j], in[i]))
            out[k++] = in[i++];
        else
            out[k++] = in[j++];
    }
    while (i < e1)  // copy remaining elements
        out[k++] = in[i++];
    while (j < e2)
        out[k++] = in[j++];
}

template <typename E, typename C = std::less<>>
void mergeSort(vector<E> &S, const C& less)
{
    typedef vector<E> vect;
    int n = S.size();
    vect v1(S);
    vect *in = &v1;
    vect v2(n);
    vect *out = &v2;
    for (int m = 1; m < n; m *= 2) // m = current run size
    {
        for (int b = 0; b < n; b += 2 * m) // merge adjacent runs of size m
        {
            merge(*in, *out, less, b, m);
        }
        std::swap(in, out);
    }
    S = *in; // copy sorted result back to S
}

