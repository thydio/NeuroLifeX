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



        //shape of a matrix (rows x columns), used to compare shapes with == and !=
        struct Size
        {
            int rows;
            int columns;
            bool operator==(const Size& other) const {return rows == other.rows && columns == other.columns;}
            bool operator!=(const Size& other) const {return !(*this == other);}

            
        };
        

        //returns the shape of this matrix
        Size size() const{
            return {rows_,columns_};
        }

        //m(i,j) access: this version lets you write to the element (m(i,j) = 5)
        //data is stored flat and row-major, so element (i,j) is at i*columns + j
        T& operator()(int row,int column){
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }
            return data[row * columns_ + column];
        }

        //m(i,j) access for const matrices: read only, returns a copy
        T operator()(int row,int column) const{
            return get(row,column);
        }

        //prints a single element
        void dispelm(int row,int column){
            if(column >= columns_ || row >= rows_|| row < 0 || column < 0){
                throw std::out_of_range("Matrix index out of range");
            }

            std::cout << data[row * columns_ + column] << std::endl;
        }
        
        //element-wise addition, with broadcasting:
        //  same shape        -> add element by element
        //  other is (rows x 1) column vector -> added to every column (this is how bias is added)
        //  other is (1 x cols) row vector    -> added to every row
        //  anything else     -> throws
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

        //element-wise subtraction, same broadcasting rules as operator+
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

        //adds one number to every element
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
        //subtracts one number from every element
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
        //multiplies every element by one number (e.g. dW * learning_rate)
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

        //returns a new matrix with rows and columns swapped: (r x c) -> (c x r)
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

        //fills every element with a random value in [low, high)
        void randomize(RandomGen& rgen,T low,T high){
            for (int i = 0; i < rows_;i++){
                for(int j =0;j < columns_;j++){
                    (*this)(i,j) = rgen.uniform(low,high);
                }
            }
        }

        //matrix multiplication: (A x B) * (B x C) -> (A x C)
        //loop order is i-j-k (not i-k-j) so the inner loop walks along rows in memory,
        //which is faster on the CPU (cache friendly)
        //relies on the new matrix m starting at all zeros (vector::resize does that)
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
        
        //element-wise multiplication (written ⊙ in the backprop formulas), same broadcasting as operator+
        //NOT the same as operator* (that one is matrix multiplication)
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

        //call on the network's OUTPUT: returns (output - expected)
        //this is the gradient of the loss L = 1/2 * sum((output - expected)^2),
        //i.e. dL/da for the last layer: the value you pass into NeuralNetwork::backward
        //TODO: if the shapes don't match this silently returns all zeros (looks like "no error");
        //      it should throw like hadamard does
        Matrix<T> grad_loss(const Matrix<T>& Expectedoutput) const{
            Matrix<T> l (this->rows(),this->columns());
            if((*this).size() == Expectedoutput.size()){
                l = ((*this) - Expectedoutput);
            }   
            return l;
        }

        //call on the GRADIENT from grad_loss: returns sum of squares = sum((output - expected)^2)
        //one number that says how wrong the network is; only used for printing/monitoring,
        //backprop itself uses grad_loss, not this
        //(note: no 1/2 here, so it's 2x the L above; fine for watching it go down)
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
