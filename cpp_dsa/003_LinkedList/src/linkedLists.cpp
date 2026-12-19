#include <iostream>
#include <vector>
#include <algorithm>
#include <forward_list>

using namespace std;

void printLinkedList(const forward_list<int>& fl) {
    cout << "fl = {" << " ";
    for (int val : fl) {
        cout << val << " ";
    }
    cout << "}" << endl;
}

int main() {
    std::forward_list<int> fl = {1, 2, 3, 4, 5};

    // Understanding the key operations of linked lists
    // 1. Push front
    fl.push_front(0); // fl = {0,1,2,3,4,5}
    printLinkedList( fl );
    
    // 2. Insert After the set iterator, it = fl.begin() 
    fl.insert_after(fl.begin(), 89); // fl = {0, 89, 1,2,3,4,5}
    printLinkedList( fl );

    // 3. Insert the n times, fl.insert_after(it, n, num)
    fl.insert_after(fl.begin(), 2, 90);  // adds two entries of 90
    printLinkedList( fl );

    // 4. Pop_front
    fl.pop_front();
    printLinkedList( fl );

    // 5. Insert a range of number / vector
    std::vector<int> v = {6,7,8,45};
    fl.insert_after(fl.begin(), v.begin(), v.end());
    printLinkedList( fl );

    // 6.  Insert at begining (after before begin)
    fl.insert_after( fl.before_begin(), -9);
    printLinkedList( fl );

    // 7. Find and insert after specific value
    auto it = std::find(fl.begin(), fl.end(), 4);
    if (it != fl.end()) {
        fl.insert_after(it, 100);
    }
    printLinkedList( fl );

    // 8. Erase after O(1)
    fl.erase_after(fl.begin());
    printLinkedList( fl );
    auto it1 = fl.begin();
    auto it2 = fl.begin();
    std::advance(it2, 3);
    fl.erase_after(it1, it2);
    printLinkedList( fl );

    // 9. Remove first element
    fl.erase_after( fl.before_begin() );
    printLinkedList( fl );
    
    // remove(value), remove all elements with specific value
    // Complexity: O(n)
    fl.remove(100);
    printLinkedList( fl );

    //remove_if(predicate) - Remove based on condition
    // Remove all even numbers
    fl.remove_if( [](int x) { return x%2 == 0; });
    printLinkedList( fl );

    // Remove all numbers greater than 10
    fl.remove_if( [](int x) { return x > 10;});
    printLinkedList( fl );

    //Sort() - Sort the linked list
    fl.sort();
    printLinkedList( fl );
    
    // Sort in descending order
    fl.sort(std::greater<int>());
    printLinkedList( fl );

    // Custom comparator
    fl.insert_after(fl.begin(), 1);
    fl.sort( [](int a, int b) {return a < b;});
    printLinkedList( fl );


    

}