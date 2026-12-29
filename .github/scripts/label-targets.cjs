'use strict'

module.exports = async function labelTargets(github, context) {
  const {repository, workflow_run: run, inputs} = context.payload
  const pulls = github.rest.pulls
  const openHere = pr => pr.state === 'open' && pr.base?.repo?.id === repository.id &&
    Number.isSafeInteger(pr.number) && pr.number > 0

  if (context.eventName === 'workflow_dispatch') {
    const input = inputs?.pr_number
    if (typeof input !== 'string' || !/^[1-9]\d{0,9}$/.test(input)) {
      throw new Error('Provide a positive PR number.')
    }
    const pull_number = Number(input)
    const {data} = await pulls.get({...context.repo, pull_number})
    if (!openHere(data) || data.number !== pull_number) throw new Error('Expected an open PR here.')
    return [pull_number]
  }

  if (context.eventName !== 'workflow_run' || run?.event !== 'pull_request' ||
      run.path !== '.github/workflows/commit-policy.yml' || run.repository?.id !== repository.id ||
      !run.head_repository?.id || !run.head_repository.owner?.login || !run.head_branch ||
      !/^[a-f0-9]{40}$/.test(run.head_sha)) return []

  // Fork runs can lack PR associations. Resolve the current head from GitHub.
  const candidates = await github.paginate(pulls.list, {
    ...context.repo, state: 'open', per_page: 100,
    head: run.head_repository.owner.login + ':' + run.head_branch
  })
  const numbers = candidates.filter(pr => openHere(pr) &&
    pr.head?.repo?.id === run.head_repository.id && pr.head.ref === run.head_branch &&
    pr.head.sha === run.head_sha).map(pr => pr.number)
  return [...new Set(numbers)]
}
