#pragma once

#include <vector>
#include <string>

#include "sample.h"


// smooth the data using a moving average of the specified number of elements,
// and downsample by the same factor
template <int N> std::vector<Sample<N>> smooth (const std::vector<Sample<N>>& S, int width)
{
  std::vector<std::array<double,N>> values (width, { { } });
  int index = 0;

  std::vector<Sample<N>> out;

  for (int el = width/2; el < S.size(); el += width) {
    std::array<double,N> avg = { };
    for (int n = el-width/2; n < el+1+width/2; n++) {
      if (n >= 0 && n < S.size())
        for (int i = 0; i < N; i++)
          avg[i] += S[n].value(i);
    }

    for (int i = 0; i < N; i++)
      avg[i] /= values.size();

    out.push_back (Sample<N> (S[el].time(), avg));
  }

  return out;
}


