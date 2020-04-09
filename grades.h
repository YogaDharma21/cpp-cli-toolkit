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

#endif
