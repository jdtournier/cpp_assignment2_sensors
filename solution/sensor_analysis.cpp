#include <iostream>
#include <stdexcept>

#include "debug.h"
#include "sensors.h"
#include "smooth.h"
#include "gradient.h"


int main (int argc, char* argv[])
{
  debug::set_verbose_mode (argc, argv);

  if (argc != 3) { // <- adjust as required
    std::cerr <<
      "ERROR: invalid number of arguments.\n\n"
      "Command usage:\n\n"
      "   sensor_analysis [options] sensor_stream report_filename\n\n";  // <- edit as required
    return 1;
  }


  try {
    // main processing block:

    Sensors sensors (argv[1]);

    auto smooth_acc = smooth (sensors.ACC(),20);
    plot_samples ("smooth ACC", smooth_acc);

    auto grad_acc = gradient (smooth_acc);
    plot_samples ("gradient of ACC", grad_acc);

    std::vector<Sample<1>> abs_acc;
    for (const auto& x : grad_acc)
      abs_acc.push_back ({ x.time(), x.abs() });

    plot_samples ("smooth absolute ACC", abs_acc);

    // end of main processing block
  }
  catch (std::exception& err) {
    // if any exceptions were thrown, we can handle them here:
    std::cerr << "ERROR: " << err.what() << " - aborting\n";
    return 1;
  }
  catch (...) { // <- the catch-all handler
    std::cerr << "ERROR: exception of unknown type was thrown - aborting\n";
    return 1;
  }

  return 0;
}
