#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

template <typename E>
class ParallelReduction{
    vector<E> arr;

public:
    ParallelReduction(const vector<E> &inputarr) : arr(inputarr) {}

    E sum()
    {
        E total = 0;
        #pragma omp parallel for reduction(+:total)                //-------------------
        for(int i=0;i<(int)arr.size();i++)
        {
            total += arr[i];
        }
        return total;
    }

    E minVal()
    {
        E minElement = numeric_limits<E>::max();
        #pragma omp parallel for reduction(min:minElement)               //-----------------
        for(int i=0;i<(int)arr.size();i++)
        {
            minElement = min(minElement , arr[i]);
        }
        return minElement;
    }

    E maxVal()
    {
        E maxElement = numeric_limits<E>::lowest();
        #pragma omp parallel for reduction(max:maxElement)              //----------------------
        for(int i=0;i<(int)arr.size();i++)
        {
            maxElement = max(maxElement , arr[i]);
        }
        return maxElement;
    }

    double mean()
    {
        E sumval = sum();
        return static_cast<double> (sumval) / arr.size();
    }
    
};

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ParallelReduction<int> pr1(arr);

    cout<<"Array is : \n";
    for(int i : arr)    cout<<i<<" ";
    cout<<endl;

    cout<<"Sum is : "<<pr1.sum()<<endl;
    cout<<"Minimum is : "<<pr1.minVal()<<endl;
    cout<<"maximum is : "<<pr1.maxVal()<<endl;
    cout<<"Mean is : "<<pr1.mean()<<endl;

    return 0;
}