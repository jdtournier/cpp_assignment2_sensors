#pragma once

#include <array>
#include <cmath>

template <int N> class Sample {
  public:
    Sample (double time, double value) : m_time (time), m_value( { value } ) { }
    Sample (double time, const std::array<double,N>& values) : m_time (time), m_value(values) { }

    double time () const { return m_time; }
    double value (int n = 0) const { return m_value[n]; }
    const std::array<double,N>& get () const { return m_value; }

    double abs () const {
      double sum = 0.0;
      for (auto x : m_value)
        sum += x*x;
      return std::sqrt (sum);
    }

  private:
    double m_time;
    std::array<double,N> m_value;
};

