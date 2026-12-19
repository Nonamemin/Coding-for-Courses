#ifndef STUDENT_H
#define STUDENT_H

#include <iosfwd>
#include <string>
#include <vector>

class Student {
public:

    struct Grade {
        std::string course;
        double      score;

        Grade();
        Grade(const std::string& c, double s);
    };

    Student();
    Student(const std::string& id,
            const std::string& name,
            const std::string& cls);
    Student(const Student& other);
    Student(Student&& other) noexcept;
    Student& operator=(const Student& other);
    Student& operator=(Student&& other) noexcept;
    ~Student();

    const std::string& id()   const;
    const std::string& name() const;
    const std::string& cls()  const;
    void setName(const std::string& v);
    void setCls(const std::string& v);

    bool empty() const;

    void addCourse(const std::string& course);
    void removeCourse(const std::string& course);
    bool hasCourse(const std::string& course) const;
    int  courseCount() const;

    bool setScore(const std::string& course, double score);
    bool getScore(const std::string& course, double& out) const;

    const std::vector<Grade>& grades() const;
    double scoreAt(int idx) const;
    void   setScoreAt(int idx, double score);

    void   resetScores();
    double total() const;
    double average() const;
    double maxScore() const;
    double minScore() const;
    std::string maxCourse() const;
    std::string minCourse() const;
    bool   pass(double line = 60.0) const;
    int    failCount(double line = 60.0) const;

    std::string toLine() const;
    bool fromLine(const std::string& line);

    bool operator<(const Student& rhs)  const;
    bool operator>(const Student& rhs)  const;
    bool operator==(const Student& rhs) const;

    friend std::ostream& operator<<(std::ostream& os, const Student& s);

    friend std::istream& operator>>(std::istream& is, Student& s);

private:
    std::string        id_;
    std::string        name_;
    std::string        cls_;
    std::vector<Grade> grades_;
};

#endif
