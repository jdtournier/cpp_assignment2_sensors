#pragma once

#include <vector>
#include <string>

#include <termviz.h>

#include "sample.h"

// plotting function - not strictly required, but nice to have to double-check!
template <int N> void plot_samples (const std::string& label, const std::vector<Sample<N>>& S)
{
  // extract time vector:
  std::vector<double> time;
  for (const auto& x : S)
    time.push_back (x.time());

  std::cout << label << ":\n";
  auto fig = termviz::figure (1024,256);
  for (int n = 0; n < N; n++) {
    // extract nth value from sample vector:
    std::vector<double> val;
    for (const auto& x : S)
      val.push_back (x.value(n));

    fig.plot (time, val);
  }
}

