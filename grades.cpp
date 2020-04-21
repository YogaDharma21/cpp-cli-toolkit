#include "grades.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>

static double normalizeScore(double score) {
    if (score < 0.0 || score > 100.0) {
        throw std::invalid_argument("Score must be between 0 and 100.");
    }
    return score;
}

std::string scoreToLetter(double score) {
    score = normalizeScore(score);
    if (score >= 90.0) return "A";
    if (score >= 85.0) return "A-";
    if (score >= 80.0) return "B+";
    if (score >= 75.0) return "B";
    if (score >= 70.0) return "B-";
    if (score >= 65.0) return "C+";
    if (score >= 60.0) return "C";
    if (score >= 50.0) return "D";
    return "F";
}

double letterToGpaPoints(const std::string& letter) {
    if (letter == "A") return 4.0;
    if (letter == "A-") return 3.7;
    if (letter == "B+") return 3.3;
    if (letter == "B") return 3.0;
    if (letter == "B-") return 2.7;
    if (letter == "C+") return 2.3;
    if (letter == "C") return 2.0;
    if (letter == "D") return 1.0;
    return 0.0;
}

double computeWeightedAverage(const std::vector<CourseGrade>& courses) {
    double weightedSum = 0.0;
    int totalCredits = 0;
    for (const auto& c : courses) {
        weightedSum += c.score * c.credits;
        totalCredits += c.credits;
    }
    if (totalCredits <= 0) {
        return 0.0;
    }
    return weightedSum / totalCredits;
}

double computeCumulativeGpa(const std::vector<CourseGrade>& courses) {
    double pointSum = 0.0;
    int totalCredits = 0;
    for (const auto& c : courses) {
        std::string letter = scoreToLetter(c.score);
        pointSum += letterToGpaPoints(letter) * c.credits;
        totalCredits += c.credits;
    }
    if (totalCredits <= 0) {
        return 0.0;
    }
    return pointSum / totalCredits;
}

bool isPassingScore(double score) {
    return score >= 60.0;
}

double highestCourseScore(const std::vector<CourseGrade>& courses) {
    if (courses.empty()) return 0.0;
    double best = courses[0].score;
    for (const auto& c : courses) {
        best = std::max(best, c.score);
    }
    return best;
}

double lowestCourseScore(const std::vector<CourseGrade>& courses) {
    if (courses.empty()) return 0.0;
    double low = courses[0].score;
    for (const auto& c : courses) {
        low = std::min(low, c.score);
    }
    return low;
}

