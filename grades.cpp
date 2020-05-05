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
        if (c.credits <= 0) continue;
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
        if (c.credits <= 0) continue;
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

double requiredFinalScore(double currentScore, double currentWeight, double targetScore) {
    if (currentWeight <= 0.0 || currentWeight >= 1.0) {
        throw std::invalid_argument("Current weight must be between 0 and 1.");
    }
    double finalWeight = 1.0 - currentWeight;
    return (targetScore - currentScore * currentWeight) / finalWeight;
}

void runGradeCalculatorMenu() {
    std::vector<CourseGrade> courses;
    int count = 0;
    std::cout << "\nHow many courses to enter? ";
    if (!(std::cin >> count) || count <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "No courses entered.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < count; ++i) {
        CourseGrade item;
        std::cout << "Course " << (i + 1) << " name: ";
        std::getline(std::cin, item.courseName);
        if (item.courseName.empty()) {
            item.courseName = "Course-" + std::to_string(i + 1);
        }
        std::cout << "Score (0-100): ";
        double score = 0.0;
        if (!(std::cin >> score) || score < 0.0 || score > 100.0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid score, skipping course.\n";
            continue;
        }
        std::cout << "Credits: ";
        int credits = 0;
        if (!(std::cin >> credits)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid credits, skipping course.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (credits <= 0) {
            std::cout << "Credits must be positive.\n";
            continue;
        }
        item.score = score;
        item.credits = credits;
        courses.push_back(item);
    }
    if (courses.empty()) {
        std::cout << "No valid courses recorded.\n";
        return;
    }
    std::cout << "\n" << std::left << std::setw(22) << "Course"
              << std::right << std::setw(8) << "Score"
              << std::setw(9) << "Credits"
              << std::setw(8) << "Grade"
              << std::setw(8) << "Status" << "\n";
    std::cout << std::string(55, '-') << "\n";
    for (const auto& c : courses) {
        std::string letter = scoreToLetter(c.score);
        std::string status = isPassingScore(c.score) ? "PASS" : "FAIL";
        std::cout << std::left << std::setw(22) << c.courseName
                  << std::right << std::setw(8) << std::fixed << std::setprecision(1) << c.score
                  << std::setw(9) << c.credits
                  << std::setw(8) << letter
                  << std::setw(8) << status << "\n";
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Weighted Average: " << computeWeightedAverage(courses) << "\n";
    std::cout << "Cumulative GPA:   " << computeCumulativeGpa(courses) << "\n";
    std::cout << "Highest / Lowest: " << highestCourseScore(courses)
              << " / " << lowestCourseScore(courses) << "\n";
}
