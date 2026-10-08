/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpointil <jpointil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 13:40:08 by alsiavos          #+#    #+#             */
/*   Updated: 2024/09/27 17:31:40 by jpointil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void	handle_quotes(char *input, int *pos, char *quote)
{
	if (input[*pos] == '\'' && *quote != '"')
	{
		if (*quote == '\'')
			*quote = '\0';
		else
			*quote = '\'';
	}
	else if (input[*pos] == '"' && *quote != '\'')
	{
		if (*quote == '"')
			*quote = '\0';
		else
			*quote = '"';
	}
}

char	*get_custom_env(t_env *env, char *var_name)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, var_name) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}
