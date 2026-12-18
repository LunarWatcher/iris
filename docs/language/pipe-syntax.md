---
{
    "title": "Pipe syntax"
}
---
# Pipe syntax

Syntax: 
* No extra arguments: `{{ "argument of any type" | FunctionName }}`
* Extra arguments: `{{ "argument of any type" | FunctionName(arg2, arg3, arg4, ...) }}`

Pipe syntax is a shorthand way to invoke a function. The left hand side of the pipe is always passed as the first argument to the function on the right hand side. This can be used to abbreviate some function calls.

## Examples

```
{{ [ 3, 2, 1 ] | sort }} # renders [1,2,3]
```

> {{ [ 3, 2, 1 ] | sort }}

```
{{ { "k": "v"} | existsIn("k") }} # renders true
```
> {{ { "k": "v"} | existsIn("k") }}
