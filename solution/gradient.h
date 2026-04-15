#pragma once

#include <vector>
#include <string>

#include "sample.h"


// smooth the data using a moving average of the specified width
template <int N> std::vector<Sample<N>> gradient (const std::vector<Sample<N>>& S)
{
  auto out = S;

  out[0] = Sample<N> (S[0].time(), { { } });
  for (int n = 1; n < out.size(); n++) {
    std::array<double,N> d;
    for (int i = 0; i < N; i++)
      d[i] = S[n].value(i) - S[n-1].value(i);

    out[n] = Sample<N> (S[n].time(), d);
  }

  return out;
}



