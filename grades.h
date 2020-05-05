#ifndef GRADES_H
#define GRADES_H

#include <string>
#include <vector>

struct CourseGrade {
    std::string courseName;
    double score;
    int credits;
};

std::string scoreToLetter(double score);
double letterToGpaPoints(const std::string& letter);
double computeWeightedAverage(const std::vector<CourseGrade>& courses);
double computeCumulativeGpa(const std::vector<CourseGrade>& courses);
bool isPassingScore(double score);
double highestCourseScore(const std::vector<CourseGrade>& courses);
double lowestCourseScore(const std::vector<CourseGrade>& courses);
double requiredFinalScore(double currentScore, double currentWeight, double targetScore);

void runGradeCalculatorMenu();

#endif
