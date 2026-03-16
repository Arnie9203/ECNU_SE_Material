```sql
CREATE TABLE POI (
	pName VARCHAR(100) PRIMARY KEY,
	x INT,
	y INT,
	category VARCHAR(100),
	CHECK (x >= 0 AND y >= 0)
);

CREATE TABLE city (
	cName CARCHAR(100) PRIMARY KEY,
	xLow INT,
	xHigh INT, 
	yLow INT, 
	yHigh INT,
	CHECK (xLow < xHigh AND yLow < yHigh));


CREATE TABLE reviews (
	poi_id INT,
	user VARCHAR(100),
	rating INT, 
	review TEXT,
	PRIMARY KEY (poi_id, user, review),
	FOREIGN KEY (poi_id) REFERENCES POI(poi_id)
);
```



```sql
create view Max_Restaurant_Review as 
select cName, pName, count(distinct user) as review_count
from (
	select c.cName, p.pName, r.user, rank() over (partition by c.cName order by cuont(r.review) desc) as rank
	from city as c
	join poi as p on (p.x between c.xLow and c.xHigh) and (p.y between c.yLow and c.yHigh)
	join reviews as r on p.pName = r.poi
	where p.restaurant = 'Restaurant'
	group by c.cName, p.pName
) as RankedRestaurants
where rank = 1
group by cName, pName;
```



```sql
select poi, max(rating) as max_rating, min(rating) as min_rating
from reviews
group by poi;
```





```sql
select poi, category
from POI, reviews
where POI.pName = poi.poi
	and user = '张平';
```



```sql
select distinct pName
from POI p
join city c on (p.x between c.xLow and c.xHigh) and (p.y between x.yLow and c.yHigh)
where c.cName = 'Shanghai' and p.category = 'Restaurant';
```



```sql
select count(distinct category)
from POI, reviews
where POI.pName = reviews.poi
group by poi, category
having avg(rating) > 4;
```

```sql
SELECT COUNT(DISTINCT p.category)
FROM POI p
JOIN reviews r ON p.pNane = r.poi
GROUP BY p.poi_id, p.category
HAVING AVG(r.rating) > 4;
```

```sql
SELECT COUNT(DISTINCT category)
FROM (
    SELECT p.category, AVG(r.rating) as avg_rating
    FROM POI p
    JOIN reviews r ON p.pName = r.poi
    GROUP BY p.poi_id, p.category
    HAVING AVG(r.rating) > 4
) AS FilteredCategories;

```

**我感觉category可以在group by那里省略，因为poi就比category划分得更细？**

**我感觉这三种写法都可以？**



```sql
select user
from (
	select user, count(*) as review_count, 
		rank() over (order by count(*) desc) as rank
	from reviews
	group by user) as ranked_users
where rank = 1;
```



在SQL中，`GRANT`语句中使用的`OPTION`关键字主要与权限授权有关。这里是一些常用的选项和修饰符，可以与`GRANT`语句一起使用来控制访问权限：

1. **WITH GRANT OPTION**:
   - 这是最常用的选项之一。它允许被授权者不仅自己使用该权限，还可以将这些权限授予其他用户。例如，如果你给某个用户`WITH GRANT OPTION`的SELECT权限，那么这个用户也可以将SELECT权限授予其他用户。

2. **WITH ADMIN OPTION** (主要用于角色):
   - 类似于`WITH GRANT OPTION`，但这主要应用于角色。授予某个用户一个角色时使用`WITH ADMIN OPTION`，那么该用户将有权限将这个角色授予其他用户。这在角色管理中非常有用，允许角色的代理管理。

3. **PUBLIC**:
   - 在某些数据库系统中，使用`GRANT`语句时可能会见到`TO PUBLIC`这种用法。这不是一个选项，而是指定将权限授予所有当前和未来的数据库用户。`PUBLIC`关键字表示对所有用户开放的公共访问权限。

4. **WITH HIERARCHY OPTION** (在支持的系统中):
   - 用于授权时，这允许在层次化数据结构上应用权限。例如，在有层次结构的数据模型中，可以允许用户不仅访问特定的行，还可以访问这些行的所有子行。

5. **IDENTIFIED BY 'password'** (在某些系统中用于创建用户):
   - 当使用`GRANT`创建用户或赋予登录数据库的权限时，某些数据库系统允许在`GRANT`语句中直接设置密码，尽管这不是标准做法，通常推荐单独使用创建用户的语句来设置密码。

6. **CASCADE** 或 **RESTRICT** (用于`REVOKE`):
   - 虽然这些不是`GRANT`的选项，但它们与权限管理密切相关，用于`REVOKE`操作，控制在撤销权限时如何处理依赖这些权限的其他对象或权限。

这些选项使得`GRANT`语句在管理数据库权限时更加灵活，允许数据库管理员根据需要精细控制权限的分配和传播。在实际使用时，应根据具体的数据库管理系统和业务需求来选择合适的选项。