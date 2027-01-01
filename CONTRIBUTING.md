# Contributing

Contributions are welcome, and so are contributors! In order to keep the codebase consistent, please follow the rules below.

## Rules

1. **Be respectful** in commit messages, comments, code and when talking to other people.
2. **Never edit the main branch directly**. Keep your changes apart on their own branch.
3. **Do not spam** maintainers for your pull requests to be accepted.
4. **Do not use AI** in order to generate source code, descriptions, documentation, and so on. Just do not use it at all. *If you generate your pull requests with AI, they will not be reviewed!*

## Steps

1. **Clone** this repository.
2. **Create a new branch**. The name of the branch must describe what you are doing on it. Use `lower-kebab-case` in branch names.
3. **Add** your changes.
4. **Test** your changes carefully.
5. **Document** your changes concisely and clearly.
6. **Submit** a pull request on GitHub.

## Setup the development environment

Before doing anything, you need to setup the development environment once you created your branch.  
Run

```sh
scripts/setup.sh
```

It will do useful things for you, such as adding `tools/` to your `PATH`.

## Recommended reading

We also recommend that you read the following documents:

* [The coding style guide](/CODING_STYLE.md)
* [The UEFI architecture overview](./uefi/ARCHITECTURE.md)