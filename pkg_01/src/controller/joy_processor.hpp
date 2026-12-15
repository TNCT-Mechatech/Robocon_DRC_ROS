
#ifndef JOY_PROCESSOR_HPP_
#define JOY_PROCESSOR_HPP_

#include <sensor_msgs/msg/joy.hpp>
#include <yaml-cpp/yaml.h>

#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>

class JoyProcessor
{
public:
    JoyProcessor(std::string yaml_path)
    {
        YAML::Node config = YAML::LoadFile(config/controller_profile.yaml)
    }
private:
    std::vector<double> max_limits;
    std::vector<double> min_limits;
};

#endif
