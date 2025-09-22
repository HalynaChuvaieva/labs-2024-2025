
#include <iostream>
#include <vector>

struct Point
{
    double x, y;
};
double area(const Point &a, const Point &b, const Point &c)
{
    return 0.5 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
}
bool is_point_in_triangle(const Point &p, const Point &a, const Point &b, const Point &c)
{
    double A = area(a, b, c);
    double A1 = area(p, b, c);
    double A2 = area(a, p, c);
    double A3 = area(a, b, p);
    return (A == A1 + A2 + A3);
}
int main()
{
    std::vector<Point> points = {
        {0, 0}, {1, 1}, {2, 0}, {0, 2}, {1, 0}, {1, 2}, {2, 2}, {0.5, 0.5}};

    int max_count = 0;
    Point best_a, best_b, best_c;

    for (size_t i = 0; i < points.size(); ++i)
    {
        for (size_t j = i + 1; j < points.size(); ++j)
        {
            for (size_t k = j + 1; k < points.size(); ++k)
            {
                int count = 0;

                for (const auto &p : points)
                {
                    if (p.x != points[i].x || p.y != points[i].y)
                    {
                        if (p.x != points[j].x || p.y != points[j].y)
                        {
                            if (p.x != points[k].x || p.y != points[k].y)
                            {
                                if (is_point_in_triangle(p, points[i], points[j], points[k]))
                                {
                                    count++;
                                }
                            }
                        }
                    }
                }
                if (count > max_count)
                {
                    max_count = count;
                    best_a = points[i];
                    best_b = points[j];
                    best_c = points[k];
                }
            }
        }
    }

    std::cout << "Точки, які утворюють трикутник, що містить максимальну кількість точок:" << std::endl;
    std::cout << "(" << best_a.x << ", " << best_a.y << "), "
              << "(" << best_b.x << ", " << best_b.y << "), "
              << "(" << best_c.x << ", " << best_c.y << ")" << std::endl;
    std::cout << "Максимальна кількість точок всередині: " << max_count << std::endl;

    return 0;
}
// #include <iostream>
// using namespace std;
// int main()
// {
//     for (int i = 10; i < 100; i++)
//     {
//         int a = i / 10;
//         int b = i % 10;
//         int m = b * 10 + a;
//         for (int j = 10; j < 100; j++)
//         {
//             int c = j / 10;
//             int d = j % 10;
//             int k = d * 10 + c;
//             if (i * j == m * k)
//             {
//                 cout << i << "*" << j << "=" << m << "*" << k << endl;
//             }
//         }
//     }
// }

// #include <iostream>
// using namespace std;
// int main()
// {
//     int n = 10;
//     while (n < 100)
//     {
//         int a = n / 10 % 10;
//         int b = n % 10;
//         int m = b * 10 + a;
//         if (n != m & m > 10)
//         {
//             cout << n << "  " << m << endl;
//         }
//         n += 1;
//     }
// }