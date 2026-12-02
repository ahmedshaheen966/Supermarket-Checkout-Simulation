// MergeSort.h
#pragma once

// دمج نصين مترتبين: [low..mid] و [mid+1..high]
template <typename T>
void merge(T* arr, T* temp, int low, int mid, int high, bool (*isBefore)(T, T)) {
    int i = low;        // مؤشر النص الشمال
    int j = mid + 1;    // مؤشر النص اليمين
    int k = low;        // مؤشر المكان في temp

    while (i <= mid && j <= high) {
        // لو اليمين لازم يسبق الشمال ناخده، غير كده ناخد الشمال
        // (الشمال بيكسب في التساوي عشان الترتيب يفضل ثابت Stable)
        if (isBefore(arr[j], arr[i])) {
            temp[k] = arr[j];
            j++;
        } else {
            temp[k] = arr[i];
            i++;
        }
        k++;
    }
    while (i <= mid) {       // الباقي من الشمال
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= high) {      // الباقي من اليمين
        temp[k] = arr[j];
        j++;
        k++;
    }
    for (k = low; k <= high; k++) {    // نرجّع النتيجة للـ array الأصلي
        arr[k] = temp[k];
    }
}

// الدالة الـ Recursive
template <typename T>
void mergeSortRec(T* arr, T* temp, int low, int high, bool (*isBefore)(T, T)) {
    if (low >= high) {
        return;                         // Base case: عنصر واحد أو أقل
    }
    int mid = (low + high) / 2;
    mergeSortRec(arr, temp, low, mid, isBefore);        // رتب الشمال
    mergeSortRec(arr, temp, mid + 1, high, isBefore);   // رتب اليمين
    merge(arr, temp, low, mid, high, isBefore);         // ادمجهم
}

// الدالة اللي بنناديها من بره
template <typename T>
void mergeSort(T* arr, int n, bool (*isBefore)(T, T)) {
    if (n < 2) {
        return;
    }
    T* temp = new T[n];      // array مؤقت واحد بس
    mergeSortRec(arr, temp, 0, n - 1, isBefore);
    delete[] temp;
}