#pragma once
#include <vector>
#include <type_traits>
#include <stdexcept>
#include <iostream>
#include <cstdint>
#include "randomgen.hpp"



template <typename T>
class Matrix{

    //restricts the matrix type to be that of numbers
    static_assert(std::is_arithmetic_v<T>,"Matrix Type Must Be A Number");
    private:
        //stores rows columns and the vector containing the actual data
        int rows_;
        int columns_;
        std::vector<T> data;
        

    public:


        //constructor intitalizes the matrix
        Matrix(int row,int column){
            rows_ = row;
            columns_ = column;
            data.resize(rows_*columns_);
        }

        //getter for the number of columns
        int columns() const{
            return columns_;
        }

        //getter for the number of rows
        int rows() const{
            return rows_;
        }



        //getter for the element at the ith row and jth column
        T get(int row,int column) const{


            //places a bounds on the row and column so that they are within the shape of the matrix
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }

            //returns the element in the ith row and jth column
            return data[row*columns_ + column];
        }


        //setter for the element but follows the same logic as getter
        void set(int row,int column,T data_){
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }
            data[row*columns_ + column] = data_;//sets the value of data
        }


    
        struct Size
        {
            int rows;
            int columns;
            bool operator==(const Size& other) const {return rows == other.rows && columns == other.columns;}
            bool operator!=(const Size& other) const {return !(*this == other);}

            
        };
        

        Size size() const{
            return {rows_,columns_};      
        }
        T& operator()(int row,int column){ 
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }
            return data[row * columns_ + column];
        }

        T operator()(int row,int column) const{
            return get(row,column);
        }
        
        void dispelm(int row,int column){
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }

            std::cout << data[row * columns_ + column] << std::endl;
        }
        
        Matrix operator+(const Matrix& other) const{
            int row = (*this).rows();
            int column = (*this).columns();
            Matrix m((*this).rows(),(*this).columns());
            if (this->size() != other.size()){
                if((this->rows() == other.rows())&&(other.columns() == 1)){ //symmetry to be added later
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) + other(i,0);
                        }
                    }

                    return m;
                }else if((this-> columns() == other.columns())&&(other.rows() == 1)){
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) + other(0,j);
                        }
                    }

                    return m;
                }else{
                    throw std::invalid_argument("Both Matricies Must Be Of The Same Size!!!");
                }
            }

          
            for(int i = 0 ; i  < row;i ++){
                for (int j = 0; j < column;j++){
                    m(i,j) = (*this)(i,j) + other(i,j);
                }
            }

            return m;
        }

         Matrix operator-(const Matrix& other) const{
            

            int row = (*this).rows();
            int column = (*this).columns();
            Matrix m((*this).rows(),(*this).columns());//symmetry to be added later
            if (this->size() != other.size()){
                if((this->rows() == other.rows())&&(other.columns() == 1)){
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) - other(i,0);
                        }
                    }

                    return m;
                }else if((this-> columns() == other.columns())&&(other.rows() == 1)){
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) - other(0,j);
                        }
                    }

                    return m;
                }else{
                    throw std::invalid_argument("Both Matricies Must Be Of The Same Size!!!");
                }
            }

          
            for(int i = 0 ; i  < row;i ++){
                for (int j = 0; j < column;j++){
                    m(i,j) = (*this)(i,j) - other(i,j);
                }
            }

            return m;
        }

        Matrix operator+(const T bias) const{
            int row = (*this).rows();
            int columns = (*this).columns();


            Matrix<T> m(row,columns);
            for(int i = 0;i < row;i++){
                for(int j =0;j < columns;j++){
                    m(i,j) = (*this)(i,j) + bias;
                }
            }

            return m;
        }
           Matrix operator-(const T bias) const{
            int row = (*this).rows();
            int columns = (*this).columns();


            Matrix<T> m(row,columns);
            for(int i = 0;i < row;i++){
                for(int j =0;j < columns;j++){
                    m(i,j) = (*this)(i,j) - bias;
                }
            }

            return m;
        }
        Matrix operator*(T scalar) const{
            Size s = this->size();

            int row = s.rows;
            int column = s.columns;


            Matrix m(row,column);

            for(int i =0;i < row;i++){
                for(int j =0; j < column;j++){
                    m(i,j) = (*this)(i,j) * scalar;
                }
            }

            return m;
        }

        Matrix Transpose() const{
            Size s = this->size();

            int row = s.rows;
            int column = s.columns;

            Matrix m(column,row);

            for(int i = 0; i < row;i++){
                for(int j = 0; j < column;j++){
                    m(j,i) = (*this)(i,j);
                }
            }
            return m;
        }

        void randomize(RandomGen& rgen,T low,T high){
            for (int i = 0; i < rows_;i++){
                for(int j =0;j < columns_;j++){
                    (*this)(i,j) = rgen.uniform(low,high);
                }
            }
        }

        Matrix operator*(const Matrix& other) const{

            int A = this->rows_;
            int B = this->columns_;
            int C = other.columns();
            

            if(other.rows() != B){
                throw std::invalid_argument("Matricies not fit for multiplication");
            }
            Matrix m(A,C);
            for (int i = 0; i < A;i++){
                for(int j = 0;j < B;j++){
                     
                    for(int k = 0; k < C;k++){
                       
                        m(i,k) += other(j,k) * (*this)(i,j);

                    }
                }
            }
            return m;

            
            
        }
        
        Matrix hadamard(const Matrix& other) const{
              int row = (*this).rows();
            int column = (*this).columns();
            Matrix m((*this).rows(),(*this).columns());//symmetry to be added later
            if (this->size() != other.size()){
                if((this->rows() == other.rows())&&(other.columns() == 1)){
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) * other(i,0);
                        }
                    }

                    return m;
                }else if((this-> columns() == other.columns())&&(other.rows() == 1)){
                    for(int i = 0;i < (*this).rows();i++){
                        for(int j = 0;j < (*this).columns();j++){
                            m(i,j) = (*this)(i,j) * other(0,j);
                        }
                    }

                    return m;
                }else{
                    throw std::invalid_argument("Both Matricies Must Be Of The Same Size!!!");
                }
            }

          
            for(int i = 0 ; i  < row;i ++){
                for (int j = 0; j < column;j++){
                    m(i,j) = (*this)(i,j) * other(i,j);
                }
            }

            return m;
        }

        Matrix<T> grad_loss(const Matrix<T>& Expectedoutput) const{
            Matrix<T> l (this->rows(),this->columns());
            if((*this).size() == Expectedoutput.size()){
                l = ((*this) - Expectedoutput);
            }   
            return l;
        }

        T loss() const{
            T los = 0;
            for(int i = 0;i < this->rows();i ++){
                for(int j = 0;j < this->columns();j ++){
                    los += (*this)(i,j)*(*this)(i,j);
                }
            }
            return los;
        }
       

};
