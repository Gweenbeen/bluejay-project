Overview document of the Bluejay Project
## Build System
```
/project
	/src
		/math
			add.bj	
		main.bj
	bjbuild.toml
```


using [typename T, typename S]:
func some_function(T value, S value) -> int { }



In file math/add.bj
```
module add;

namspace math
{
external func add(int a, int b) -> int {};
external func sub(int a, int b) -> int {};
}

export namespace math;
```

In file main.bj
```
module main;

import math.add;

func main(string[] args) -> int
{
	int result = math::add(10, 20);
	return 0;
}
```

Alternatively
```
import math.add;
import namespace math;

int result = add(10, 20);
```

Another example

```
module print;

func print(string s, ...) -> void;
func println(string s, ...) -> void;
```
# Status
| Feature | Status | Description
|---|---|---|
| String Interner | Stable | Awaiting tests
| Options Parsing | Todo | 

# Features
## Variables
Variables are declared as so
```
int some_var := 50;
```
Variables are initialized using the `:=` operator. Variables must be initialized before being assigned to. When an uninitialized variable is assigned to, it raises a compiler warning. Uninitialized variables should be initialized using the `unsafe` keyword.

```
int smome_var := unsafe;
```
## Types
There are primitive types to represent integers, floating point literals, characters, booleans, and strings.

`uint8`  an unsigned 8-bit integer
`uint16`  an unsigned 16-bit integer
`uint32`  an unsigned 32-bit integer
`uint64`  an unsigned 64-bit integer
`int8`  a signed 8-bit integer
`int16`  a signed 16-bit integer
`int32`  a signed 32-bit integer
`int64`  a signed 64-bit integer
`int`  either a 32-bit or 64-bit signed integer. It's exact width is compiler defined.
`uint` either a 32-bit or 64-bit unsigned integer. It's exact width is compiler defined.
`float32`  a 32-bit floating point literal.
`float64`  a 64-bit floating point literal
`address`  either a 32-bit or 64-bit unsigned integer to be used for bit math.
`char8`  an 8-bit character
`char16` a 16-bit character
`boolean` either `true`or `false`.
`string`  a string.
`auto`  a type-deduced variable.

There are container types.
`array` an array of elements.
`tuple` a pair of 2 objects.
`enum` an enumerator.
`class` a class.
`union` a union.
## Pointers
Pointers store a memory address. All pointers have the same 64-bit width.

```
int* x := ...;
float* y := ...;

assert(sizeof(x) == sizeof(y)); // Yes
```

```
ptr int x;
```

You can take the address of a variable

```
int x := 50;
int* y := &x;

assert(&x == y);
```

```
int x := 50;
int* y := addrof x;

assert(addrof x == y);
```

To access the value of the variable being pointed to, you dereference the pointer.

```
int* x := unsafe;
*x = 50;
```

```
deref x = 50;
```
## References
References are aliases to variables.

```
int x := 50;
int& y = x;

assert(x == y);
```
## Arrays
Array is a dedicated type that stores contiguous values. They are declared using brackets or with the `array` keyword.
```
int[] numbers = { 1, 2, 3, 4, 5 };
```
or
```
array<int> numbers = { 1, 2, 3, 4, 5 };
```

Arrays decay to pointers, which means that

```
int[] a := null;
```

Is the same as

```
int* a := null;
```

When an array is passed as an argument to a function, it decays to a pointer. Because an array points to reserved stack memory, it has a fixed length. You cannot modify values beyond it's length.

```
int[4] a = unsafe;
a[6] = 5; // Undefined behavior
```

But attempting to modify the address without copying the preexisting values will create a dangling pointer.

```
int[4] arr := { 1, 2, 3, 4 };
a = reserve(sizeof(int) * 5) // Create space for one more int

arr[5] = 5;

for (auto& i in arr) { // Only the number 5 will be printed, while numbers 1 through 4 will print garbage values
	std::println(i); 
}
```

To avoid this, a dynamic array must be manually managed using the heap.

### Function pointers 
```
address* x = func(x, y) -> int;
```
### Multi-dimensional arrays
```
int[][] arr = {
	{1, 2, 3, 4, 5},
	{1, 2, 3, 4, 5},
};
```
## Element Index Arrays
Object members can be accessed through indexing.

Suppose you have a class 'Obj'
```
class Obj
{
	int x;
	int y;
	bool z;
};
```

You could initialize an object as such

```
class Obj arr = {
	[0] = 5,
	[1] = 10,
	[2] = true,
};
```

However, this will cause undefined behavior if the struct members are unaligned.
## Tuples
A tuple is an array of pairs. Unlike arrays or structs, tuples are initialized using parenthesis.

```
// Where 'T' is a type, and 'x' and 'y' are values of type 'T'
tuple<T, T>[] foo = ( {x, y}, ... );
```
## Enumerators
```
enum Foo
{
	A = 1,
	B = 2,
	C = 3,
};
```

```
enum Foo
{
	A = 2000,
	B, // equals 2001
	C = 1,
	D, // equals 2
};
```
### Typed enumerators
```
enum<char> Foo
{
	A = 'c',
}
```
### Anonymous Enumerators
## Classes
Classes are declared using the `class` keyword.

```
class SomeClass { ... };
```

Objects

```
// Where 'T' is the type
class SomeClass<T, ...> some_class{};
````

Objects can also be declared using uninitialized values

```
class SomeClass some_class = unsafe;
```

### Access Modifiers

In the body of a class, specific execution regions can be defined
`public` defines members that can be accessed by objects of the same type or inherited class
`private` defines members that can not be accessed by objects of the same or inherited class
`protected` defined members that can be used by child objects of the same or inherited class
### Inheritance
Classes can inherit each others members.
```
class A { ... }
class B inherits A { ... }
```
### Generics

```
class Foo using[T]
{
	T some_number;
};
```

```
class Foo using[T, size N]
{
	T[] arr;
	
	func operator[](size index) -> T& {
		return arr[index]
	}
}
```

## Unions
```
union Foo
{
	int x;
	int y;
	int z;
};
```

```
union Foo foo = {};
foo = (Foo::y)(some_value);
```

## Strings
Strings are a built-in type.

```
string msg = "Hello, world!";
```

The language supports 3 types of strings: default strings, C-style null terminated strings, and Pascal strings.

Internally, strings are loosely represented as:

```
struct CodeGenTypeStringBuilder
{
	const unsigned char *ptr;
	unsigned long length;
};
```

### Format-strings
Format strings create runtime strings using variables. You can create them using the `fstring` operator. Format strings can only be used as expressions.

To append a variable to a format string, enclose it in "{}" brackets.

```
int number = 50;
string some_string := fstring("The number is {number}.");
```

Format-strings can be used in place of regular variadic printing functions. For example, instead of:

```
int age := 30;
std::println("My age is {}!", age);
```

You can do:

```
int age := 30;
string message = fstring("My age is {age}!");
std::println(msg);
```

Or, alternatively:

```
int age := 30;
std::println(fstring("My age is {age}!"));
```

## Functions
Functions are declared using the `func` keyword.

```
func some_function(int x, ...) -> int { ... }
```

When a function is declared using the `no_return` keyword, it will not return control to its caller at the end of execution. A no-return function containing a return statement will raise a warning.

```
// Legal
func no_return function(void) -> int
{
	...
}

// Raises a warning
func no_return function(void) -> int
{
	... 
	return some_number;
}
```

### Variadic Arguments
Variadic arguments can be used as so
```
func variadic_function(string t, int...) -> void
{
	address* arg = vargs_start;
	address* end = vargs_end;
	
	while (arg != end) {
		process(arg);
		++arg;
	}
}

variadic_function("string", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
```
Or, alternatively
```
func variadic_function(string t, ...) -> void
{
	address[] args = {
		[0] = args_start,
		.__last__ = vargs_end,
	}
	
	for (auto i in args) {
		process(i);
	}
}
```

### Function Pointers
Functions pointers store the memory address of an executable function.

```
address* f := func(...) -> int;
```

### Nested Functions

```
func a(void) -> void
{
	func b(void) -> void
	{
		
	}
}
```

### Lambdas

```
{
	auto sort = func[&](ptr int first, ptr int last) -> void { ... };
}
```


## Control Flow
If statements are declared 

### For In
```
int[] arr = { 1, 2, 3, 4, 5 }
arr[const begin*] = arr[0];
arr[const end*] = arr[length(arr)];

for (auto& i in arr) {
	std::println(fstring("{i}"));
}
```

```

### Variadic For Loops
Whereas a standard for-loop contains 3 declarations, commonly a variable, condition, and increment, a variadic for-loop allows between one and infinite declarations.

```
// Regular for-loop
for(int i := 0; i != 10; ++i)
{
	...
}

// Variadic for-loop
for(int i := 0; i != 10; int j := 0; ...)
{
	...
}
```
### Jumps
`break` exits a loop and `continue` repeats a loop. They only work in loops. They ignores non-loops regardless of nesting.

```
while () {
	if () {
		if () {
			if () {
				break;
			}
		}
	}
}
```


`goto` jumps to a named execution region before running anything below.
```
func some_func(void) -> void
{
goto end;
	std::println("doesnt execute");
label end;
	std::println("executes");
}
```

This is allowed

```
func x(void) -> void {
label jump:
	printf("hello!");
}

func y(void) -> void {
	goto jump;
}
```
### Indirect Goto
Indirect `goto` statements allow users to store labels as addresses.
```
address[] op := {
	(&label)op_one,
	(&label)op_two,
	...
};

label op_one:
...
label op_two:
...
```
### Try
`try` defines a region that manages it's own resources.
```
try(process()) {
	...
} except(PROCESS_ERROR e) {
	...
} recover() {
	...
} fail {
	...
};
```
### Loops
The `loop` keyword represents an isolated execution region that repeats indefinitely.

```
loop { }
```

The ```before``` ```during``` and ```then``` keywords can be used in loops.

```
loop
{
	before:
	// ...
	during:
	// ...
	then:
	// ...
}
```
```before``` defines the code that runs at the start of a loop.
```during``` defines the body of the loop that repeats indefinitely.
```then``` defines the region that executes only after the loop is finished.

Loops are the fundamental representation of control flow. All types of control flow is lowered into loops. For example

```
for (int i = 0; i < 5; ++i) {
	...
}
```

Is the same as

```
loop {
before:
	int i = 0;
	
during:
	if (i < 5) {
		break;
	}
	++i;
}
```
## Error Catching
#### Assertions
Assertions can be used to catch bugs. 
```
assert(x == y);
```
If an assertion is defined with a message, it will log the error using that message when triggered
```
assert(x == y, "Expected TRUE.");
```
There are 2 kinds of assertions.

Ordinary assertions declared using `assert` will print messages at run time. Assertions can be completely disabled using `--no-assert`

Assertions declared using `staticassert` will raise errors at compile time.  
```
staticassert(type(some_variable) is int);
```
#### Assumptions
Assumptions do not raise errors.
## Anonymous Scopes
Blocks can be declared without being attached to a symbol.

```
int x := 5;

{
	int y := x + 10;
}
```

The body exists in a separate scope.

### 

```

## Operators

```
address* b = copy(a);
move(a, b);
```

## Modifiers

`const`
`mutable`
`volatile`
`atomic`
`safe`
`unsafe`

```
force inline func foo() -> void { ... }
```

```
func foo() -> int { ... }

int expression = force staticeval foo();
```

## Modules
Module name is declared at the top of the function. There can only be one module declaration.

```
module name;
```

```
module math;

namespace math
{

func add(int a, int b) -> int;
func sub(int a, int b) -> int;

export add;
export sub;

};
```

```
import math;

int a := 10;
int b := 20;
int sum := math::add(a, b);
```

```
import math.add;
```

Dependency graph is precompiled using Bluejay build system

```
project Thing;

$compiler := bjcc;
$flags := -S -O3;

let out := app.exe

if $$debug = true {
	$flags := -O0
};

let src := {
	src/std/math.bj,
	src/std/string.bj,
};

$entry = src/main.bj

make (entry, out)

```

