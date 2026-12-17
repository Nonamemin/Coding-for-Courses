#ifndef MYVEC_HPP
#define MYVEC_HPP
#include <initializer_list>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <cassert>
template <typename T> class Vector {
public:
	
	Vector(const int& dim) :dimension(dim) { 
		if (dim > 0) { 
			data = new T[dimension];
			std::cout << "using dim to construct..." << std::endl; }
		else { 
			throw std::invalid_argument("dimension should be positive"); 
		}
	}
	Vector() = default;
	Vector(const std::initializer_list<T>& list) :dimension(list.size()) {
		data = new T[dimension];
		std::copy(list.begin(), list.end(), data);
		std::cout << "using initializer list to construct..." << std::endl;
	}
	~Vector() {
		delete [] data;
		std::cout << "deleting..." << std::endl;
	}
	Vector(const Vector& other) {
		T* nd = new T[other.dimension];
		if (this != &other) {
			for (int i = 0;i < other.dimension;i++) {
				nd[i] = other.data[i];
			}
		}

		this->data = nd;
		this->dimension = other.dimension;
		std::cout << "copying..." << std::endl;
	}
	Vector& operator=(const Vector& other) {
		if (this != &other) {
			T* nd = new T[other.dimension];
			for (int i = 0;i < other.dimension;i++) {
				nd[i] = other.data[i];
			}

			delete[]data;
			this->dimension = other.dimension;
			this->data = nd;
		}
		return *this;
	}
	int dim() {
		return dimension;
	}
	const T* begin() const{
		return data;
	}
	const T* end() const{
		return data + dimension;
	}
	
	T& x() {
		assert(dimension > 0);
		return data[0];
	}
	const T& x() const{
		assert(dimension > 0);
		return data[0];
	}
	T& y() {
		assert(dimension > 1);
		return data[1];
	}
	const T& y() const{
		assert(dimension > 1);
		return data[1];
	}
	T& z() {
		assert(dimension > 2);
		return data[2];
	}
	const T& z() const{
		assert(dimension > 2);
		return data[2];
	}
	T& w() {
		assert(dimension > 3);
		return data[3];
	}
	const T& w() const{
		assert(dimension > 3);
		return data[3];
	}
	Vector operator+(const Vector& other) {
		Vector temp(dimension);
		if (temp.dimension != other.dimension) { throw std::invalid_argument("Incompatible vector dimensions"); }
		for (int i = 0;i < dimension;i++) {
			temp.data[i] = data[i];
			temp.data[i] += other.data[i];
			
		}
		return temp;
	}
	Vector operator-(const Vector& other) {
		Vector temp(dimension);
		if (dimension != other.dimension) { throw std::invalid_argument("Incompatible vector dimensions"); }
		for (int i = 0;i < dimension;i++) {
			temp.data[i] = data[i];
			temp.data[i] -= other.data[i];
			
		}
		return temp;
	}
	T operator*(const Vector& other) {
		T temp = 0;
		if (dimension != other.dimension) { throw std::invalid_argument("Incompatible vector dimensions"); }
		for (int i = 0;i < dimension;i++) {
			temp += data[i] * other.data[i];
		}
		return temp;
	}
	const T& operator[](int i) const{
		if (i < dimension && i >= 0) { return data[i]; }
		else { throw std::invalid_argument("invalid access"); }
	}
	T& operator[](int i) {
		if (i < dimension && i >= 0) { return data[i]; }
		else { throw std::invalid_argument("invalid access"); }
	}
	void sort() {
		if (dimension > 1) {
			std::sort(data, data + dimension);
		}
	}
	int get() const{
		return dimension;
	}
	Vector& delete_dim(int n) {
		assert(n > 0 && dimension - n > 0);
		T* nd = new T[dimension-n];
		for (int i = 0;i <dimension - n;i++) {
			nd[i] = data[i];
		}
		delete [] data;
		data = nd;
		dimension -= n;
		return *this;
	}
	Vector& add_dim(int n) {
		assert(n > 0);
		T* nd = new T[dimension + n];
		for (int i = 0;i < dimension;i++) {
			nd[i] = data[i];
		}
		delete[]data;
		data = nd;
		dimension += n;
		return *this;
	}
	friend std::ostream& operator<<(std::ostream& os, const Vector& vec) {
		for (int i = 0;i < vec.dimension;i++) {
			os << vec.data[i] << " ";
		}
		return os;
	}
	friend std::istream& operator>> (std::istream& is, Vector& vec) {
		for (int i = 0;i < vec.dimension;i++) {
			is >> vec.data[i];
		}
		return is;
	}

private:
	int dimension = 1;
	T* data = nullptr;
};

#endif