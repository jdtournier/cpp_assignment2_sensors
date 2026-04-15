#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "sensors.h"
#include "debug.h"


Sensors::Sensors (const std::string& filename)
{
  debug::log ("reading sensor stream from file \"" + filename + "\"...");

  std::ifstream instream (filename);
  if (!instream)
    throw std::runtime_error ("failed to open sensor file \"" + filename + "\"");

  std::string line;
  while (std::getline (instream, line)) {
    if (line.empty())
      continue;

    std::istringstream linestream (line);
    double time, value;
    std::string label;
    linestream >> time >> label >> value;
    if (label == "ECG")
      m_ECG.push_back ({ time, value });
    else if (label == "GSR")
      m_GSR.push_back ({ time, value });
    else if (label == "TEMP")
      m_TEMP.push_back ({ time, value });
    else if (label == "ACC") {
      double value2, value3;
      linestream >> value2 >> value3;
      m_ACC.push_back ({ time, { value, value2, value3 } });
    }

    if (!linestream)
      throw std::runtime_error ("error while reading data from sensors file \"" + filename + "\"\n"
         "  Offending line: \"" + line + "\"");
  }

  debug::log ("sensors file \"" + filename + "\" read successfully, and contains:");
  debug::log ("  ECG: " + std::to_string(m_ECG.size()) + " samples");
  debug::log ("  GSR: " + std::to_string(m_GSR.size()) + " samples");
  debug::log ("  TEMP: " + std::to_string(m_TEMP.size()) + " samples");
  debug::log ("  ACC: " + std::to_string(m_ACC.size()) + " samples");

  if (debug::verbose_mode)
    display();
}

