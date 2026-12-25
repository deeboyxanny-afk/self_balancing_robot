// File:          my_controller.cpp
// Date:
// Description:
// Author:
// Modifications:

// You may need to add webots include files such as
// <webots/DistanceSensor.hpp>, <webots/Motor.hpp>, etc.
// and/or to add some other includes
#include <webots/Robot.hpp>
#include <webots/Motor.hpp>
#include <webots/gyro.hpp>
#include <webots/Accelerometer.hpp>
#include <webots/InertialUnit.hpp>
#include <webots/PositionSensor.hpp>
#include <cmath>

#define TIME_STEP 8
#define MAX_SPEED 1000.0

// All the webots classes are defined in the "webots" namespace
using namespace webots;

// This is the main program of your controller.
// It creates an instance of your Robot instance, launches its
// function(s) and destroys it at the end of the execution.
// Note that only one instance of Robot should be created in
// a controller program.
// The arguments of the main function can be specified by the
// "controllerArgs" field of the Robot node
int main(int argc, char **argv) {
  // create the Robot instance.
  Robot *robot = new Robot();

  // You should insert a getDevice-like function in order to get the
  // instance of a device of the robot. Something like:
  //  Motor *motor = robot->getMotor("motorname");
  //  DistanceSensor *ds = robot->getDistanceSensor("dsname");
  //  ds->enable(timeStep);
 Motor *left_motor= robot->getMotor("motor_1");
 Motor *right_motor= robot->getMotor("motor_2");
   left_motor->setPosition(INFINITY);
 right_motor->setPosition(INFINITY);
  left_motor->setVelocity(0.0);
  right_motor->setVelocity(0.0);
 
 //PositionSensor
 PositionSensor *left_Ps= robot->getPositionSensor("ps_1");
 PositionSensor *right_Ps=robot->getPositionSensor("Ps_2");
 left_Ps->enable(TIME_STEP);
 right_Ps->enable(TIME_STEP);
 
 //imu
 InertialUnit *imu= robot->getInertialUnit("imu");
 imu->enable(TIME_STEP);
 
 //Accelerometer
 Accelerometer *acc= robot->getAccelerometer("accelerometer");
 acc->enable(TIME_STEP);
 
 //Gyro
 Gyro *gyr=robot->getGyro("gyro");
 gyr->enable(TIME_STEP);
 
 //PID
 double Kd= 10.0;
 double Kp= 300.0;
 double Ki= 250.0;
 
 //PID Variables
 double  target_angle= 0.0;
 double  error= 0;
 double integral= 0.0;
 
 double Pid_output= 0.0;
 
   // Main loop:
  // - perform simulation steps until Webots is stopping the controller
  while (robot->step(TIME_STEP) != -1) {
    // Read the sensors:
    // Enter here functions to read sensor data, like:
    //  double val = ds->getValue();
    //PositionSensor
    double left_distance =left_Ps->getValue(); 
    double right_distance =right_Ps->getValue(); 
  
    // Process sensor data here
    
    //Accelerometer
    double acc_x= acc->getValues()[0];
    double acc_y= acc->getValues()[1];
    double acc_z= acc->getValues()[2];
  
     
    //InertialUnit
      const double *rpy= imu->getRollPitchYaw();
      double roll=rpy[0];
      double pitch= rpy[1];
      double yaw= rpy[2];
         
    //Gyro
    const double *gyr_values= gyr->getValues();
    double gyr_x= gyr_values[0];
    double gyr_y= gyr_values[1];
    double gyr_z= gyr_values[2];
   
    // Enter here functions to send actuator commands, like:
    //  motor->setPosition(10.0);
    
    
    //PID
   double dt = TIME_STEP/1000.0; 
   double angular_vel= gyr->getValues()[0];
   
          error = target_angle - roll;
   double P= Kp*error;
          integral += error *dt;
   double I= Ki*integral;
   double D= -Kd*angular_vel;
          Pid_output= -(P+I+D);
    //motor
    left_motor->setVelocity(Pid_output);
     right_motor->setVelocity(Pid_output);
     
      std::cout<<"roll:" <<roll<<std::endl;
     std::cout<<"error:" <<error<<std::endl;
     std::cout<<"P:" <<P<<","<<"I:"<<I<<","<<"D:"<<D<<std::endl;
     std::cout<<"Pid_output:"<<Pid_output<<std::endl;
     
     
     
  };

  // Enter here exit cleanup code.

  delete robot;
  return 0;
  }
