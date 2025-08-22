#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;

    vector<pair<int,int>> rectangles(n);
    for(int i = 0; i < n; i++){
        int x,y;
        cin >> x >> y;
        rectangles[i] = {x/2, y/2}; // divide by 2
    }
    //here we divide by 2 in order to work with the right-top section of the plane
    //and since all the widths and heights are divisible by 2 , the final answer will be
    //the for a single section like this multiplied by 4

    sort(rectangles.begin(), rectangles.end()); // sort by X

    // iterate through the rectangles and store the maxY value for each x(section)
    vector<pair<int,int>> u;
    for(size_t i = 0; i < rectangles.size();){
        size_t j = i;
        int x = rectangles[i].first, maxY=rectangles[i].second;
        while(j < rectangles.size() && rectangles[j].first == x){
            maxY = max(maxY, rectangles[j].second);
            ++j;
        }
        u.emplace_back(x, maxY);
        i=j;
    }

    //in order to eliminate redundant rectangles that a fully overlapped we use a trick
    //since it can be proven that the final shape will have a decreasing Y over and increasing X
    //we construct a vector front called a "Pareto front", that will make tradeoffs in this set of maxY
    //rectangles. Rather than considering all the rectangles we limit we only store the larger ones

    vector<pair<int,int>> front;
    for(auto &p:u){
        // if it finds a greater Y than the previous ones it removes them
        // ensure strictly decreasing Y
        // * that shape is bigger and covers the previous ones
        while(!front.empty() && p.second >= front.back().second)
            front.pop_back();
        front.push_back(p);
    }

    // sweep along X (like a sweep line algorithm)
    long long ans=0;
    if(!front.empty()){
        // this is the base case for the first line
        ans = 1LL * front[0].first * front[0].second;
        for(size_t i=1;i<front.size();i++) {
            // the rest of the lines will be calculated using the width (w[i] - w[i-1], from the front) * maxY for that section
            ans += 1LL * (front[i].first - front[i-1].first) * front[i].second;
        }
    }

    cout << ans << " " <<ans*4 << "\n";
}
