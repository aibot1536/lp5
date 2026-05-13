#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

template <typename E>
class ParallelSorting
{
    vector<E> arr;

    void mergeArrays(int left , int mid , int right)
    {
        int i = left , j = mid+1 , k = 0;
        vector<E> temp(right-left+1 , 0);

        while(i <= mid && j <= right)
        {
            if(arr[i] <= arr[j])    temp[k++] = arr[i++];
            else                    temp[k++] = arr[j++];
        }

        while(i <= mid)             temp[k++] = arr[i++];
        while(j <= right)           temp[k++] = arr[j++];

        for(int idx = left,k=0 ; idx <= right ; idx++,k++)
        {
            arr[idx] = temp[k];
        }
    }

    void SequentialMergeSortHelper(int left,int right)
    {
        if(left >= right)    return;
        int mid = left + (right-left)/2;
        SequentialMergeSortHelper(left,mid);
        SequentialMergeSortHelper(mid+1,right);
        mergeArrays(left,mid,right);
    }

    void ParallelMergeSortHelper(int left,int right,int depth)
    {
        if(left >= right)   return;
        int mid = left + (right-left)/2;

        if(depth <= 3)
        {
            #pragma omp task shared(arr)                                    //-----------------
            ParallelMergeSortHelper(left,mid,depth+1);

            #pragma omp task shared(arr)                                    //-----------------
            ParallelMergeSortHelper(mid+1,right,depth+1);

            #pragma omp taskwait                                            //-----------------
        }
        else
        {
            SequentialMergeSortHelper(left,mid);
            SequentialMergeSortHelper(mid+1,right);
        }
        mergeArrays(left,mid,right);
    }

    public:

    ParallelSorting(const vector<E> &inputArr) : arr(inputArr) {}

    void SequentialBubbleSort() 
    {
        auto start = chrono::high_resolution_clock::now();

        int n = arr.size();
        bool swapped = true;

        for(int i=0;i<n-1 && swapped;i++)
        {
            swapped = false;
            for(int j=0;j<n-1;j++)
            {
                if(arr[j] > arr[j+1])
                {
                    swap(arr[j],arr[j+1]);
                    swapped = true;
                }
            }
        }

        auto end = chrono::high_resolution_clock::now();
        cout<<"Time : "<<chrono::duration_cast<chrono::microseconds> (end-start).count();
        cout<<endl;
    }

    void ParallelBubbleSort()
    {
        auto start = chrono::high_resolution_clock::now();

        int n = arr.size();
        bool swapped = true;

        for(int i=0;i<n-1 && swapped;i++)
        {
            swapped = false;

            #pragma omp parallel for shared(arr)                          //-------------------
            for(int j=0;j<n-1;j+=2)
            {
                if(arr[j] > arr[j+1])
                {
                    swap(arr[j],arr[j+1]);
                    #pragma omp critical                                  //-------------------
                    swapped = true;
                }
            }

            #pragma omp parallel for shared(arr)                          //-------------------
            for(int j=1;j<n-1;j+=2)
            {
                if(arr[j] > arr[j+1])
                {
                    swap(arr[j],arr[j+1]);
                    #pragma omp critical                                  //-------------------
                    swapped = true;
                }
            }
        }
        auto end = chrono::high_resolution_clock::now();
        cout<<"Time : "<<chrono::duration_cast<chrono::microseconds> (end-start).count();     
        cout<<endl;   
    }

    void SequentialMergeSort()
    {
        auto start = chrono::high_resolution_clock::now();

        SequentialMergeSortHelper(0,arr.size()-1);
        
        auto end = chrono::high_resolution_clock::now();
        cout<<"Time : "<<chrono::duration_cast<chrono::microseconds> (end-start).count(); 
        cout<<endl;
    }

    void ParallelMergeSort()
    {
        auto start = chrono::high_resolution_clock::now();

        #pragma omp parallel                                                  //----------------
        {
            #pragma omp single                                                //----------------
            ParallelMergeSortHelper(0,arr.size()-1,0);
        }
        
        auto end = chrono::high_resolution_clock::now();
        cout<<"Time : "<<chrono::duration_cast<chrono::microseconds> (end-start).count(); 
        cout<<endl;
    }

    void printArray() 
    {
        cout << "Sorted array: ";
        for (auto it : arr) cout << it << " ";
        cout << endl;
    }

};

int main()
{
    vector<int> arr = {5, 3, 10, 20, 0, -1};

    cout << "Original array: ";
    for (auto it : arr) cout << it << " ";
    cout << "\n\n";

    ParallelSorting<int> ps1(arr);
    ps1.SequentialBubbleSort();
    ps1.printArray();
    cout<<endl;

    ParallelSorting<int> ps2(arr);
    ps2.ParallelBubbleSort();
    ps2.printArray();
    cout<<endl;

    ParallelSorting<int> ps3(arr);
    ps3.SequentialMergeSort();
    ps3.printArray();
    cout<<endl;

    ParallelSorting<int> ps4(arr);
    ps4.ParallelMergeSort();
    ps4.printArray();
    cout<<endl;


    return 0;
}