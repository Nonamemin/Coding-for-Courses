#include "Student.h"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>

Student::Grade::Grade()
    : course(),
      score(0.0)
{
}

Student::Grade::Grade(const std::string& c, double s)
    : course(c),
      score(s)
{
}

Student::Student()
    : id_(),
      name_(),
      cls_(),
      grades_()
{
}

Student::Student(const std::string& id, const std::string& name, const std::string& cls)
    : id_(id),
      name_(name),
      cls_(cls),
      grades_()
{
}

Student::Student(const Student& other)
    : id_(other.id_),
      name_(other.name_),
      cls_(other.cls_),
      grades_(other.grades_)
{
}

Student::Student(Student&& other) noexcept
    : id_(std::move(other.id_)),
      name_(std::move(other.name_)),
      cls_(std::move(other.cls_)),
      grades_(std::move(other.grades_))
{
    other.id_.clear();
    other.name_.clear();
    other.cls_.clear();
    other.grades_.clear();
}

Student& Student::operator=(const Student& other)
{
    if (this != &other) {
        id_     = other.id_;
        name_   = other.name_;
        cls_    = other.cls_;
        grades_ = other.grades_;
    }
    return *this;
}

Student& Student::operator=(Student&& other) noexcept
{
    if (this != &other) {
        id_     = std::move(other.id_);
        name_   = std::move(other.name_);
        cls_    = std::move(other.cls_);
        grades_ = std::move(other.grades_);
        other.id_.clear();
        other.name_.clear();
        other.cls_.clear();
        other.grades_.clear();
    }
    return *this;
}

Student::~Student() = default;

const std::string& Student::id() const
{
    return id_;
}

const std::string& Student::name() const
{
    return name_;
}

const std::string& Student::cls() const
{
    return cls_;
}

void Student::setName(const std::string& v)
{
    name_ = v;
}

void Student::setCls(const std::string& v)
{
    cls_ = v;
}

bool Student::empty() const
{
    return id_.empty() && name_.empty() && cls_.empty() && grades_.empty();
}

void Student::addCourse(const std::string& course)
{
    if (course.empty() || hasCourse(course)) {
        return;
    }
    grades_.push_back(Grade(course, 0.0));
}

void Student::removeCourse(const std::string& course)
{
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].course == course) {
            grades_.erase(grades_.begin() + static_cast<std::ptrdiff_t>(i));
            return;
        }
    }
}

bool Student::hasCourse(const std::string& course) const
{
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].course == course) {
            return true;
        }
    }
    return false;
}

int Student::courseCount() const
{
    return static_cast<int>(grades_.size());
}

bool Student::setScore(const std::string& course, double score)
{
    if (score < 0.0 || score > 100.0) {
        return false;
    }
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].course == course) {
            grades_[i].score = score;
            return true;
        }
    }
    grades_.push_back(Grade(course, score));
    return true;
}

bool Student::getScore(const std::string& course, double& out) const
{
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].course == course) {
            out = grades_[i].score;
            return true;
        }
    }
    return false;
}

const std::vector<Student::Grade>& Student::grades() const
{
    return grades_;
}

double Student::scoreAt(int idx) const
{
    if (idx < 0 || idx >= static_cast<int>(grades_.size())) {
        return 0.0;
    }
    return grades_[static_cast<std::size_t>(idx)].score;
}

void Student::setScoreAt(int idx, double score)
{
    if (idx < 0 || idx >= static_cast<int>(grades_.size())) {
        return;
    }
    if (score < 0.0 || score > 100.0) {
        return;
    }
    grades_[static_cast<std::size_t>(idx)].score = score;
}

void Student::resetScores()
{
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        grades_[i].score = 0.0;
    }
}

double Student::total() const
{
    double sum = 0.0;
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        sum += grades_[i].score;
    }
    return sum;
}

double Student::average() const
{
    if (grades_.empty()) {
        return 0.0;
    }
    return total() / static_cast<double>(grades_.size());
}

double Student::maxScore() const
{
    if (grades_.empty()) {
        return 0.0;
    }
    double m = grades_[0].score;
    for (std::size_t i = 1; i < grades_.size(); ++i) {
        if (grades_[i].score > m) {
            m = grades_[i].score;
        }
    }
    return m;
}

double Student::minScore() const
{
    if (grades_.empty()) {
        return 0.0;
    }
    double m = grades_[0].score;
    for (std::size_t i = 1; i < grades_.size(); ++i) {
        if (grades_[i].score < m) {
            m = grades_[i].score;
        }
    }
    return m;
}

std::string Student::maxCourse() const
{
    std::string best;
    double bestScore = -1.0;
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (bestScore < 0.0 || grades_[i].score > bestScore) {
            bestScore = grades_[i].score;
            best = grades_[i].course;
        }
    }
    return best;
}

std::string Student::minCourse() const
{
    std::string worst;
    double worstScore = 1e9;
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].score < worstScore) {
            worstScore = grades_[i].score;
            worst = grades_[i].course;
        }
    }
    return worst;
}

bool Student::pass(double line) const
{
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].score < line) {
            return false;
        }
    }
    return true;
}

int Student::failCount(double line) const
{
    int cnt = 0;
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (grades_[i].score < line) {
            ++cnt;
        }
    }
    return cnt;
}

std::string Student::toLine() const
{
    std::ostringstream os;
    os << id_ << '|' << name_ << '|' << cls_ << '|';
    for (std::size_t i = 0; i < grades_.size(); ++i) {
        if (i > 0) {
            os << ';';
        }
        os << grades_[i].course << '=' << grades_[i].score;
    }
    return os.str();
}

bool Student::fromLine(const std::string& line)
{
    std::vector<std::string> field;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '|') {
            field.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(line[i]);
        }
    }
    field.push_back(cur);
    if (field.size() < 3) {
        return false;
    }

    if (field.size() < 4 || field[3].empty()) {
        return false;
    }
    if (field[0].empty()) {
        return false;
    }

    std::vector<Grade> parsed;
    std::stringstream gs(field[3]);
    std::string item;
    while (std::getline(gs, item, ';')) {
        if (item.empty()) {
            continue;
        }
        std::string::size_type pos = item.rfind('=');
        if (pos == std::string::npos) {
            continue;
        }
        std::string course = item.substr(0, pos);
        std::istringstream is(item.substr(pos + 1));
        double score = 0.0;
        if (!(is >> score)) {
            continue;
        }
        parsed.push_back(Grade(course, score));
    }

    id_    = field[0];
    name_  = field[1];
    cls_   = field[2];
    grades_ = parsed;
    return true;
}

bool Student::operator<(const Student& rhs) const
{
    if (average() != rhs.average()) {
        return average() < rhs.average();
    }
    return id_ < rhs.id_;
}

bool Student::operator>(const Student& rhs) const
{
    return rhs < *this;
}

bool Student::operator==(const Student& rhs) const
{
    return id_ == rhs.id_;
}

std::ostream& operator<<(std::ostream& os, const Student& s)
{
    os << "学号:" << s.id_ << "  姓名:" << s.name_ << "  班级:" << s.cls_
       << "  总分:" << std::fixed << std::setprecision(1) << s.total()
       << "  平均:" << s.average();
    if (s.grades_.empty()) {
        os << "  [尚未录入成绩]";
        return os;
    }
    os << "  各科:";
    for (std::size_t i = 0; i < s.grades_.size(); ++i) {
        if (i > 0) {
            os << " ";
        }
        os << s.grades_[i].course << "=" << s.grades_[i].score;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Student& s)
{
    Student tmp;
    std::string id, name, cls;
    if (!(is >> id >> name >> cls)) {
        is.setstate(std::ios_base::failbit);
        return is;
    }
    tmp.id_  = id;
    tmp.name_ = name;
    tmp.cls_  = cls;

    s = tmp;
    return is;
}
