#include "staubli.h"

#include <RBDyn/parsers/urdf.h>

#include  <filesystem>
namespace fs = std::filesystem;

namespace
{

// This is set by CMake, see CMakeLists.txt
static const std::string STAUBLI_DESCRIPTION_PATH = "@STAUBLI_TX2_60_DESCRIPTION_PATH@/../../../";

} // namespace

namespace mc_robots
{

StaubliRobotModule::StaubliRobotModule(const std::string &name) : mc_rbdyn::RobotModule(STAUBLI_DESCRIPTION_PATH + name + "_description/share/" + name + "_description", name)
{
  // True if the robot has a fixed base, false otherwise
  bool fixed = true;

  urdf_path = path + "/urdf/" + name + ".urdf"; 

  // Makes all the basic initialization that can be done from an URDF file
  init(rbd::parsers::from_urdf_file(urdf_path, fixed));

  std::cout << path << std::endl;

  auto convexPath = path + "/convex/" + name;
  for(const auto & b : mb.bodies())
  {
    auto ch = fs::path{convexPath} / (b.name() + "-ch.txt");
    if(fs::exists(ch))
    {
      _convexHull[b.name()] = {b.name(), ch.string()};
      _collisionTransforms[b.name()] = sva::PTransformd::Identity();
    }
  }

  // // Define a minimal set of self-collisions
  _minimalSelfCollisions = {
      {"base_link", "link_2", 0.01, 0.001, 0.0},
      {"base_link", "link_3", 0.01, 0.001, 0.0},
      {"base_link", "link_4", 0.01, 0.001, 0.0},
      {"base_link", "link_5", 0.01, 0.001, 0.0},
      {"base_link", "link_6", 0.01, 0.001, 0.0},

      {"link_1", "link_3", 0.01, 0.001, 0.0},
      {"link_1", "link_4", 0.01, 0.001, 0.0},
      {"link_1", "link_5", 0.01, 0.001, 0.0},
      {"link_1", "link_6", 0.01, 0.001, 0.0},

      {"link_2", "link_4", 0.01, 0.001, 0.0},
      {"link_2", "link_5", 0.01, 0.001, 0.0},
      {"link_2", "link_6", 0.01, 0.001, 0.0}};
  _commonSelfCollisions = _minimalSelfCollisions;

  //Ref joint order
  _ref_joint_order = {"joint_1", "joint_2",
		      "joint_3", "joint_4", "joint_5", "joint_6"
  };

  rsdf_dir = path + "/rsdf/" + name + "/";
  calib_dir = path + "/calib";

  _stance["joint_1"] = {mc_rtc::constants::toRad(90)};
  _stance["joint_2"] = {mc_rtc::constants::toRad(10)};
  _stance["joint_3"] = {mc_rtc::constants::toRad(110)};
  _stance["joint_4"] = {mc_rtc::constants::toRad(0)};
  _stance["joint_5"] = {mc_rtc::constants::toRad(0)};
  _stance["joint_6"] = {mc_rtc::constants::toRad(0)};
}

} // namespace mc_robots
