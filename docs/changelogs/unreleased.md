---
{
    "type": "changelog",
    "hidden": true
}
---
## Language changes

### Changed

* Macros accepted globally now throw an exception if they define a name that conflicts with a builtin.

## API changes

{% include "partials/api-changes.iris" %}

### Changed

* BREAKING: Removed `FunctionStorage::add_builtin`
  * This was not used internally, and because of the hard link to specific pre-defined operations, is unlikely to be useful to anyone else.
  * For now, it's still legal to add standard functions with the same name as a builtin as an overload.
* Adding a function or global macro with the same name and signature (argument count) as a builtin or already-defined function now throws an exception rather than quietly failing
