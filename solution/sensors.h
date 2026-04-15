#pragma once

#include <vector>
#include <string>

#include "sample.h"
#include "plot_samples.h"

class Sensors {
  public:
    Sensors (const std::string& filename);

    const std::vector<Sample<1>>& ECG() const { return m_ECG; }
    const std::vector<Sample<1>>& GSR() const { return m_GSR; }
    const std::vector<Sample<1>>& TEMP() const { return m_TEMP; }
    const std::vector<Sample<3>>& ACC() const { return m_ACC; }

    void display() const {
      plot_samples ("ECG", m_ECG);
      plot_samples ("GSR", m_GSR);
      plot_samples ("TEMP", m_TEMP);
      plot_samples ("ACC", m_ACC);
    }

  private:
    std::vector<Sample<1>> m_ECG, m_GSR, m_TEMP;
    std::vector<Sample<3>> m_ACC;
};
